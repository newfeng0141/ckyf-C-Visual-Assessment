// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的三个我方单位类

class:
private:
std::string name_;
int hp_;
int max_hp_;
int atk_;
int bp_;

public:
     Unit( std::string name, int hp, int atk,int bp)
      : name_(std::move(name)), hp_(hp), max_hp_(hp),
        atk_(atk),bp_(bp) {}
 
     virtual ~Unit() = default;
     virtual bool IsHero() const = 0;
     
     
}  // namespace abyss

#endif  // ROBOT_H_
