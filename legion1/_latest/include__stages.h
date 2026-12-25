// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {

// 在这里声明构造三关的函数
struct EnemySpec {
    enum class Kind {
        Goblin ,KuLou,GuWei,FaShi,Dragon};
    Kind kind;
    std::string id;
    std::string name;
    int hp;
    int atk;
    double resist = 0.0;
};

    std::string StageName(int index);

    std::vector<EnemySpec>StageEnemies(int index);
    std::shared_ptr<Unit>MakeEnemy(const EnemySpec& spec);
}  // namespace abyss

#endif  // STAGES_H_
