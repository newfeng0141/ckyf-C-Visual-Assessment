// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的三个我方单位类
    class Cleric: public Unit {
    public:
        Cleric(std::string id,std::string name,int hp,int atk)
        :Unit(std::move(id),std::move(name),hp,atk) {}

        void OnTurn(BattleContext& ctx) override;
        bool IsHero() const override{return true;};
    };

    class Shield : public Unit {
    private:
        int armor_;

    public:
        Shield(std::string id,std::string name,int hp,int atk,int armor)
            :Unit(std::move(id),std::move(name),hp,atk),armor_(armor){}

        bool IsHero() const override{return true;};

        int TakeDamage(int damage) override;
    };

    class Warrior : public Unit {
    private:
        int armor_;

    public:
        Warrior(std::string id,std::string name,int hp,int atk,int armor)
            :Unit(std::move(id),std::move(name),hp,atk),armor_(armor){}

        bool IsHero() const override{return true;}

        int TakeDamage(int damage) override;
    };


}  // namespace abyss

#endif  // ROBOT_H_
