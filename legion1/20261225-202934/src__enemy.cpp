#include "enemy.h"

#include <cmath>
#include <memory>
#include <string>

#include "report.h"

namespace abyss {

namespace {
// 整数百分比抗性：damage*(100-resist_pct)/100，向下取整，至少 1 点
int ResistDamage(int damage, int resist_pct) {
    const int dmg = damage * (100 - resist_pct) / 100;
    return dmg < 1 ? 1 : dmg;
}
const int kFormResist[3] = {50, 0, 10};       // 冰霜 / 烈焰 / 岩石
const char* kFormName[3] = {"冰霜", "烈焰", "岩石"};
}  // namespace

// 在这里实现所有敌人类型
int GuWei::TakeDamage(int damage) {
    const int reduced = ResistDamage(damage, static_cast<int>(resist_ * 100 + 0.5));
    return Unit::TakeDamage(reduced);
}

void FaShi::ZhaoHuan(BattleContext &ctx) {
    if (static_cast<int>(ctx.AliveOf(false).size()) >= 5) return;
    ctx.SpawnEnemy("skel" + std::to_string(++seq_), "召唤骷髅", 35, 11);
}

void FaShi::OnTurn(BattleContext &ctx) {
    ++turn_;
    if (turn_ % 3 == 0) ZhaoHuan(ctx);
    // 给「我方」血量最低且未满血者回 14（法师站敌方，所谓敌人即我方）
    auto heroes = ctx.AliveOf(true);
    Unit* lowest = nullptr;
    for (Unit* h : heroes) {
        if (!h->Alive() || h->Hp() >= h->MaxHp()) continue;
        if (lowest == nullptr || h->Hp() < lowest->Hp()) lowest = h;
    }
    if (lowest != nullptr) lowest->Heal(14);
}

int Dragon::Power() const {
    const int base = Unit::Power();
    if (form_ == Form::Frost) return base * 7 / 10;
    if (form_ == Form::Flame) return base * 15 / 10;
    return base;
}

int Dragon::TakeDamage(int damage) {
    const int reduced = ResistDamage(damage, kFormResist[static_cast<int>(form_)]);
    return Unit::TakeDamage(reduced);
}

void Dragon::Exchange() {
    form_ = (form_ == Form::Frost) ? Form::Flame : (form_ == Form::Flame) ? Form::Rock
                                                                         : Form::Frost;
    resist_ = kFormResist[static_cast<int>(form_)] / 100.0;
}

void Dragon::OnTurn(BattleContext &ctx) {
    ++turn_;
    // 龙血 ≤ 25% → 龙灵现身（只一次），巨龙回满并停手
    if (!soul_spawned_ && Hp() * 4 <= MaxHp()) {
        soul_spawned_ = true;
        Msg("巨龙的身躯裂开，龙灵从中浮现。");
        Heal(MaxHp() - Hp());
        ctx.SpawnEnemyUnit(std::make_shared<LongLing>("soul", "龙灵", 90, 28));
        return;
    }
    // 每 4 回合切换形态并石化血量最高的我方
    if (turn_ % 4 == 0) {
        Exchange();
        Msg(std::string("巨龙切换为") + kFormName[static_cast<int>(form_)] + "形态。");
        auto heroes = ctx.AliveOf(true);
        Unit* target = nullptr;
        for (Unit* h : heroes) {
            if (!h->Alive()) continue;
            if (target == nullptr || h->Hp() > target->Hp()) target = h;
        }
        if (target != nullptr) {
            ctx.Petrify(target->Id(), 2);
            Msg(target->Name() + "被石化。");
        }
    }
}

int LongLing::TakeDamage(int damage) {
    const int reduced = ResistDamage(damage, static_cast<int>(resist_ * 100 + 0.5));
    return Unit::TakeDamage(reduced);
}

void LongLing::OnTurn(BattleContext& ctx) {
    // 灵魂侵蚀：绕过护甲，直接扣基类血量
    for (Unit* hero : ctx.AliveOf(true)) {
        if (!hero->Alive()) continue;
        const int dmg = hero->Unit::TakeDamage(20);
        Attack(Id(), hero->Id(), dmg);
        if (!hero->Alive()) Die(hero->Id());
    }
}

}  // namespace abyss
