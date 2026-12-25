#include "robot.h"

namespace abyss {

// 在这里实现三个我方单位

int Warrior::TakeDamage(int damage) {
    const int reduced=std::max(0,damage-armor_);
    return Unit::TakeDamage(reduced);
}





 int Shield::TakeDamage(int damage) {
    const int reduced=std::max(0,damage-armor_);
    return Unit::TakeDamage(reduced);
    }

void Cleric:: OnTurn(BattleContext& ctx){
    const auto allies=ctx.AliveOf(true);
    if (allies.empty())return;

    auto it = std::max_element(allies.begin(),allies.end(),[](Unit*a,Unit*b) {
        return(a->MaxHp()-a->Hp()<(b->MaxHp()-b->Hp()));
    });
    if ((*it)->MaxHp()-(*it)->Hp()>0) {
        (*it)->Heal(15);
    }
}
}  // namespace abyss
