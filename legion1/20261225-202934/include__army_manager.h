// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>
#include<unordered_map>

#include "unit.h"

namespace abyss {

// 在这里声明你的管理类
    class ArmyManager:public BattleContext {
    private:
        // 析构顺序与登场顺序一致：先英雄、后敌人（成员按声明的逆序析构）
        std::unordered_map<std::string,int> petrified_;
        std::vector<std::shared_ptr<Unit>>enemies_;
        std::vector<std::shared_ptr<Unit>>heroes_;

    public:
        void AddHero(std::shared_ptr<Unit>u);
        void AddEnemy(std::shared_ptr<Unit>u);

        void SpawnEnemy(const std::string &id, const std::string &name, int hp, int atk) override;
        void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override;
        std::vector<Unit*>AliveOf(bool hero_side)override;
        void Petrify(const std::string &unit_id, int turns) override;

        bool IsPetrified(const std::string& id)const;
        void TickPetrify();
    };
}  // namespace abyss

#endif  // ARMY_MANAGER_H_
