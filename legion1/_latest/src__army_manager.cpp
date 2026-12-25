#include "army_manager.h"

#include <unordered_map>

#include "enemy.h"

namespace abyss {

// 在这里实现管理类
    void ArmyManager::AddHero(std::shared_ptr<Unit> u) {
    heroes_.push_back(std::move(u));
}

    void ArmyManager::AddEnemy(std::shared_ptr<Unit> u) {
        u->Announce();
        enemies_.push_back(std::move(u));
    }

    void ArmyManager::SpawnEnemy(const std::string &id, const std::string &name, int hp, int atk) {
        auto u =std::make_shared<KuLou>(id,name,hp,atk);
        u->Announce();
        enemies_.push_back(std::move(u));
    }

    void ArmyManager::SpawnEnemyUnit(std::shared_ptr<class Unit> unit) {
        unit->Announce();
        enemies_.push_back(std::move(unit));
    }

    std::vector<Unit *> ArmyManager::AliveOf(bool hero_side) {
        auto& vec =hero_side?heroes_:enemies_;
        std::vector<Unit*>out;
        for (auto& u:vec)
            if (u->Alive()) out.push_back(u.get());
        return out;
    }

    void ArmyManager::Petrify(const std::string &unit_id, int turns) {
        petrified_[unit_id]=turns;
    }

    bool ArmyManager::IsPetrified(const std::string &id) const {
        const auto it = petrified_.find(id);
        return it !=petrified_.end() && it->second>0;
    }

    void ArmyManager::TickPetrify() {
        for (auto& kv:petrified_)
            if (kv.second>0) --kv.second;
    }
}
  // namespace abyss
