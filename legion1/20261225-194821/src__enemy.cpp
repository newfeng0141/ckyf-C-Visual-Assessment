#include "enemy.h"

#include <cmath>

#include "report.h"
namespace abyss {

// 在这里实现所有敌人类型
int GuWei::TakeDamage(int damage) {
    const int reduced=static_cast<int>(std::round(damage*(1-resist_)));
    return Unit::TakeDamage(reduced);
}

void FaShi::ZhaoHuan(BattleContext &ctx) {
    if (static_cast<int>(ctx.AliveOf(false).size())>=5)return;
    ctx.SpawnEnemy("skeleton_"+std::to_string(++seq_),"kulou",35,11);
}


void FaShi::OnTurn(BattleContext &ctx) {
    ++turn_;
    if (turn_%3==0)ZhaoHuan(ctx);
    auto foes=ctx.AliveOf(false);
    if (!foes.empty()) {
        auto it =std::min_element(foes.begin(),foes.end(),
            [](Unit* a,Unit* b){return a->Hp()<b->Hp();});
        (*it)->Heal(14);
    }
}

int Dragon::Power() const {
   const double mul=(form_== Form::Frost)?0.7:(form_==Form::Flame)?1.5:1.0;
    return static_cast<int>(std::floor(atk_*mul));
}

int Dragon::TakeDamage(int damage) {
    const int reduced=static_cast<int>(std::round(damage*(1.0-resist_)));
    return Unit::TakeDamage(reduced);
}

void Dragon::Exchange() {
    form_=(form_==Form::Frost)?Form::Flame:(form_==Form::Flame)?Form::Rock:
    Form::Frost;

    resist_=(form_==Form::Frost)?0.5:(form_==Form::Flame)?0.0:0.1;
}

void Dragon::OnTurn(BattleContext &ctx) {
    ++turn_;
    if (turn_%4==0) {
        Exchange();
        auto heroes = ctx.AliveOf(true);
        if (!heroes.empty()) {
            auto it=std::max_element(heroes.begin(),heroes.end(),
                [](Unit*a,Unit*b){return a->Hp()<b->Hp();});
            ctx.Petrify((*it)->Id(),2);
        }
    }

}
    int LongLing::TakeDamage(int damage) {
    const int reduced = static_cast<int>(std::round(damage * (1.0 - resist_)));
    return Unit::TakeDamage(reduced);
}

    void LongLing::OnTurn(BattleContext& ctx) {
    if (blessed_)return;
    for (Unit* hero : ctx.AliveOf(true)) {
        const int dmg = hero->TakeDamage(20);
        Attack(Id(), hero->Id(), dmg);
        if (!hero->Alive()) Die(hero->Id());
    }
}

}  // namespace abyss
