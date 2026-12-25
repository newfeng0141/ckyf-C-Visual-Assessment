#include "robot.h"

namespace abyss {

// 在这里实现三个我方单位

int Warrior::TakeDamage(int damage) {
    // 护甲固定减伤，但至少挨 1 点；基类再做「不超过剩余血量」截断
    const int reduced = std::max(1, damage - armor_);
    return Unit::TakeDamage(reduced);
}

int Shield::TakeDamage(int damage) {
    const int reduced = std::max(1, damage - armor_);
    return Unit::TakeDamage(reduced);
}

void Cleric::OnTurn(BattleContext& ctx) {
    const auto allies = ctx.AliveOf(true);
    if (allies.empty()) return;

    // 找「失血最多」的队友（排除自己），治疗不超过 15
    int worst_lost = 0;
    Unit* worst = nullptr;
    for (Unit* a : allies) {
        if (a == this || !a->Alive()) continue;
        const int lost = a->MaxHp() - a->Hp();
        if (lost > worst_lost) {
            worst_lost = lost;
            worst = a;
        }
    }
    if (worst != nullptr) {
        worst->Heal(std::min(15, worst_lost));
    }
}

}  // namespace abyss
