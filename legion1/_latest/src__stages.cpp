// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include"stages.h"
#include"enemy.h"
namespace abyss {
    // 在这里定义三关的配置
    std::string StageName(int index) {
        switch (index) {
            case 0:return "腐化前哨";
            case 1:return "深渊召唤";
            case 2:return "深渊巨龙";
            default:return "";
        }
    }

    std::shared_ptr<Unit> MakeEnemy(const EnemySpec &spec) {
        using Kind = EnemySpec::Kind;
        switch (spec.kind) {
            case Kind::Goblin:
                return std::make_shared<Goblin>(spec.id,spec.name,spec.hp,spec.atk);
            case Kind::KuLou:
                return std::make_shared<KuLou>(spec.id,spec.name,spec.hp,spec.atk);
            case Kind::GuWei:
                return std::make_shared<GuWei>(spec.id,spec.name,spec.hp,spec.atk,spec.resist);
            case Kind::FaShi:
                return std::make_shared<FaShi>(spec.id,spec.name,spec.hp,spec.atk);
            case Kind::Dragon:
                return std::make_shared<Dragon>(spec.id,spec.name,spec.hp,spec.atk,spec.resist);
        }
        return nullptr;
    }
    std::vector<EnemySpec> StageEnemies(int index) {
        using Kind = EnemySpec::Kind;
        switch (index) {
            case 0:
                return {
                {Kind::Goblin, "gob1", "哥布林", 55, 16},
                {Kind::Goblin, "gob2", "哥布林", 55, 16},
                {Kind::KuLou, "a1", "骷髅弓箭手", 40, 12},
                {Kind::KuLou, "a2", "骷髅弓箭手", 40, 12},
                {Kind::KuLou, "a3", "骷髅弓箭手", 40, 12},
            };
            case 1:
                return {
                {Kind::FaShi, "mage", "深渊法师", 130, 15},
                {Kind::GuWei, "sg1", "骨甲卫士", 75, 18, 0.3},
                {Kind::GuWei, "sg2", "骨甲卫士", 75, 18, 0.3},
            };
            case 2:
                return {
                {Kind::Dragon, "dragon", "深渊巨龙", 360, 32, 0.5},
            };
            default:
                return {};

        }
    }
}  // namespace abyss
