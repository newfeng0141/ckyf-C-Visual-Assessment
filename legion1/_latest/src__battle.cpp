
// 在这里实现三关的主循环
#include "battle.h"

#include <iostream>
#include <memory>
#include <utility>
#include <vector>

#include "army_manager.h"
#include "report.h"
#include "robot.h"
#include "stages.h"
#include "enemy.h"

    namespace abyss {
namespace {

// 我方攻击目标：取敌方列表里第一个还活着的
Unit* PickEnemyTarget(const std::vector<Unit*>& foes) {
    if (foes.empty()) return nullptr;
    return foes.front();
}

// 敌方攻击目标：优先布莱恩，他倒了再打别人
Unit* PickHeroTarget(const std::vector<Unit*>& heroes) {
    if (heroes.empty()) return nullptr;
    for (Unit* h : heroes) {
        if (h->Id() == "shield") return h;
    }
    return heroes.front();
}

void AddHero(ArmyManager& mgr, std::shared_ptr<Unit> u) {
    u->Announce();
    mgr.AddHero(std::move(u));
}

// 打一关：true = 敌方全灭获胜，false = 我方全灭
bool FightStage(ArmyManager& mgr,bool blessed) {
    bool soul_spawned=false;
    for (int round = 1;; ++round) {
        // 精灵祝福：龙灵出现后，每回合开始时全体存活回 12
        if (blessed && soul_spawned) {
            for (Unit* hero : mgr.AliveOf(true)) {
                hero->Heal(12);
            }
        }

        // 1. 我方依次出手
        for (Unit* hero : mgr.AliveOf(true)) {
            if (mgr.IsPetrified(hero->Id())) continue;
            // 艾琳：有队友被石化时，花一回合净化他（这回合不治疗也不攻击）
            if (hero->Id() == "cleric") {
                Unit* pet = nullptr;
                for (Unit* ally : mgr.AliveOf(true)) {
                    if (mgr.IsPetrified(ally->Id())) { pet = ally; break; }
                }
                if (pet != nullptr) {
                    mgr.Petrify(pet->Id(), 0);
                    Msg("艾琳净化了" + pet->Name());
                    continue;
                }
            }
            continue;  // 艾琳不普攻


            hero->OnTurn(mgr);
            Unit* target = PickEnemyTarget(mgr.AliveOf(false));
            if (target != nullptr) {
                const int dmg = target->TakeDamage(hero->Power());
                Attack(hero->Id(), target->Id(), dmg);
                if (!target->Alive()) Die(target->Id());
            }
        }
        if (mgr.AliveOf(false).empty()) return true;
        mgr.TickPetrify();  // 我方回合结束：石化回合数减一
        // 龙血 ≤ 25%：龙灵现身，巨龙回满血并停手
        if (!soul_spawned) {
            for (Unit* e : mgr.AliveOf(false)) {
                if (e->Id() == "dragon" && e->Hp() * 4 <= e->MaxHp()) {
                    soul_spawned = true;
                    e->Heal(e->MaxHp());
                    mgr.SpawnEnemyUnit(std::make_shared<LongLing>("soul", "龙灵", 90, 28,blessed));
                    Msg("龙灵现身！");
                    break;
                }
            }
        }

        // 2. 敌方依次出手
        for (Unit* enemy : mgr.AliveOf(false)) {
            enemy->OnTurn(mgr);
            if (soul_spawned && enemy->Id() == "dragon") continue;  // 巨龙已停手

            Unit* target = PickHeroTarget(mgr.AliveOf(true));
            if (target != nullptr) {
                const int dmg = target->TakeDamage(enemy->Power());
                Attack(enemy->Id(), target->Id(), dmg);
                if (!target->Alive()) Die(target->Id());
            }
        }
        if (mgr.AliveOf(true).empty()) return false;
    }
}

}  // namespace

void RunAllStages() {
    int total_score=0;
    for (int stage = 0; stage < 3; ++stage) {
        StageMark(stage + 1, StageName(stage));

        // 每关重建队伍：三个英雄重置满血，不跨关继承
        ArmyManager mgr;
        AddHero(mgr, std::make_shared<Warrior>("warrior", "卡尔文", 150, 24, 2));
        AddHero(mgr, std::make_shared<Shield>("shield", "布莱恩", 180, 11, 4));
        AddHero(mgr, std::make_shared<Cleric>("cleric", "艾琳", 130, 4));

        for (const EnemySpec& spec : StageEnemies(stage)) {
            auto u = MakeEnemy(spec);
            u->Announce();
            mgr.AddEnemy(std::move(u));
        }

        if (!FightStage(mgr,total_score>=180)) {
            Msg("全员倒下，止步于此");
            std::cout << "LOSE\n";
            return;
        }
        // 计分：前两关满分 100，每阵亡一名我方扣 10 分；
        //       第 3 关击杀巨龙与龙灵 = 满分 100 + 额外 40
        int score = 0;
        if (stage == 2) {
            score = 140;
        } else {
            const int alive = static_cast<int>(mgr.AliveOf(true).size());
            score = 100 - 10 * (3 - alive);
        }
        total_score += score;
        Msg("本关得分 " + std::to_string(score) + "，累计 " + std::to_string(total_score));


    }
    std::cout << "WIN\n";
}

}  // namespace abyss


