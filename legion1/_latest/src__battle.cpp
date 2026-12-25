#include "battle.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "army_manager.h"
#include "enemy.h"
#include "report.h"
#include "robot.h"
#include "stages.h"

namespace abyss {
namespace {

void AddHero(ArmyManager& mgr, std::shared_ptr<Unit> u) {
    u->Announce();
    mgr.AddHero(std::move(u));
}

bool HasSoul(ArmyManager& mgr) {
    for (Unit* e : mgr.AliveOf(false)) {
        if (e->Id() == "soul") return true;
    }
    return false;
}

std::string FirstPetrifiedHero(ArmyManager& mgr) {
    for (Unit* h : mgr.AliveOf(true)) {
        if (mgr.IsPetrified(h->Id())) return h->Id();
    }
    return "";
}

// 一回合：我方依次出手 → 敌方依次出手
void OneRound(ArmyManager& mgr, bool blessed) {
    // 祝福：龙灵在场时，每回合开始全体存活回 12
    if (blessed && HasSoul(mgr)) {
        for (Unit* h : mgr.AliveOf(true)) h->Heal(12);
    }

    // ---- 我方出手 ----
    for (Unit* hero : mgr.AliveOf(true)) {
        if (!hero->Alive()) continue;
        if (mgr.IsPetrified(hero->Id())) continue;

        // 艾琳：先净化被石化的队友，否则治疗；她不普攻
        if (hero->Id() == "cleric") {
            const std::string pet = FirstPetrifiedHero(mgr);
            if (!pet.empty()) {
                mgr.Petrify(pet, 0);
                Msg("艾琳净化了被石化的同伴。");
                continue;
            }
            hero->OnTurn(mgr);
            continue;
        }

        // 我方攻击目标 = 敌方登场顺序里第一个还活着的（新召唤的排最后）
        auto enemies = mgr.AliveOf(false);
        if (enemies.empty()) break;
        Unit* target = enemies.front();
        const int dmg = target->TakeDamage(hero->Power());
        Attack(hero->Id(), target->Id(), dmg);
        if (!target->Alive()) Die(target->Id());
    }

    // ---- 敌方出手 ----
    for (Unit* enemy : mgr.AliveOf(false)) {
        if (!enemy->Alive()) continue;
        enemy->OnTurn(mgr);
        if (!enemy->Alive()) continue;

        // 龙灵不普攻（侵蚀已由 OnTurn 输出）；巨龙在龙灵出现后停手
        if (enemy->Id() == "soul") continue;
        if (enemy->Id() == "dragon" && HasSoul(mgr)) continue;

        auto heroes = mgr.AliveOf(true);
        if (heroes.empty()) break;
        Unit* target = nullptr;
        for (Unit* h : heroes) {
            if (h->Id() == "shield") { target = h; break; }
        }
        if (target == nullptr) target = heroes.front();
        const int dmg = target->TakeDamage(enemy->Power());
        Attack(enemy->Id(), target->Id(), dmg);
        if (!target->Alive()) Die(target->Id());
    }
}

// 打一关：true = 敌方全灭获胜，false = 我方全灭
bool FightStage(ArmyManager& mgr, int max_round, bool blessed) {
    for (int r = 0; r < max_round; ++r) {
        if (mgr.AliveOf(false).empty()) return true;
        if (mgr.AliveOf(true).empty()) return false;
        OneRound(mgr, blessed);
        mgr.TickPetrify();  // 回合结束后递减，石化持续 2 回合
    }
    return mgr.AliveOf(false).empty();
}

void BuildTeam(ArmyManager& mgr) {
    // 先构造三名英雄（输出 3 条 CTOR），再依次公布（3 条 SPAWN）
    auto warrior = std::make_shared<Warrior>("warrior", "卡尔文", 150, 24, 2);
    auto shield = std::make_shared<Shield>("shield", "布莱恩", 180, 11, 4);
    auto cleric = std::make_shared<Cleric>("cleric", "艾琳", 130, 4);
    AddHero(mgr, warrior);
    AddHero(mgr, shield);
    AddHero(mgr, cleric);
}

}  // namespace

void RunAllStages() {
    bool all_win = true;

    // ---------------- 第 1 关 ----------------
    {
        StageMark(1, "腐化前哨");
        ArmyManager mgr;
        BuildTeam(mgr);
        for (const EnemySpec& spec : StageEnemies(0)) mgr.AddEnemy(MakeEnemy(spec));
        Msg("腐化前哨，敌影逼近。");
        if (!FightStage(mgr, 200, false)) all_win = false;
    }

    // ---------------- 第 2 关 ----------------
    if (all_win) {
        StageMark(2, "深渊召唤");
        ArmyManager mgr;
        BuildTeam(mgr);
        for (const EnemySpec& spec : StageEnemies(1)) mgr.AddEnemy(MakeEnemy(spec));
        Msg("深渊法师在裂缝里念咒。");
        if (!FightStage(mgr, 300, false)) all_win = false;
    }

    // ---------------- 第 3 关 ----------------
    if (all_win) {
        StageMark(3, "深渊巨龙");
        ArmyManager mgr;
        BuildTeam(mgr);
        for (const EnemySpec& spec : StageEnemies(2)) mgr.AddEnemy(MakeEnemy(spec));
        Msg("巨龙盘踞在深处。");
        if (!FightStage(mgr, 500, true)) all_win = false;
    }

    std::cout << (all_win ? "WIN" : "LOSE") << '\n';
}

}  // namespace abyss
