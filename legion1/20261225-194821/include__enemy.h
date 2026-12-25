// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型
class Goblin:public Unit {
public:
    Goblin(std::string id,std::string name,int hp,int atk)
        :Unit(std::move(id),std::move(name),hp,atk){}
    bool IsHero() const override{return false;};

};

class KuLou : public Unit {
public:
    KuLou(std::string id,std::string name,int hp,int atk)
        :Unit(std::move(id),std::move(name),hp,atk){}
    bool IsHero() const override{return false;};
};

class GuWei : public Unit {
private:
    double resist_;

public:
    GuWei(std::string id,std::string name,int hp,int atk,double resist)
        :Unit(std::move(id),std::move(name),hp,atk),resist_(resist){}
    [[nodiscard]] bool IsHero() const override{return false;};
    int TakeDamage(int damage) override;
};

class FaShi : public Unit {
private:
    int turn_ =0;
    int seq_ =0;
public:
    FaShi(std::string id,std::string name,int hp,int atk)
        :Unit(std::move(id),std::move(name),hp,atk){}
    [[nodiscard]] bool IsHero() const override{return false;};

    void OnTurn(BattleContext& ctx) override;
    void ZhaoHuan(BattleContext& ctx);
};
    enum class Form{Frost,Flame , Rock};
class Dragon : public Unit {
private:
    double resist_;
    Form form_ =Form::Frost;
    int turn_=0;

public:
    Dragon(std::string id,std::string name,int hp,int atk,double resist)
        :Unit(std::move(id),std::move(name),hp,atk),resist_(resist){}
    [[nodiscard]] bool IsHero() const override{return false;};

    int Power() const override;
    int TakeDamage(int damage) override;
    void Exchange();
    void OnTurn(BattleContext &ctx) override;
};
    class LongLing : public Unit {
    private:
        double resist_ = 0.3;
        bool blessed_;

    public:
        LongLing(std::string id, std::string name, int hp, int atk,bool blessed)
            : Unit(std::move(id), std::move(name), hp, atk),blessed_(blessed) {}

        [[nodiscard]] bool IsHero() const override { return false; }
        int TakeDamage(int damage) override;
        void OnTurn(BattleContext& ctx) override;
    };


}  // namespace abyss

#endif  // ENEMY_H_
