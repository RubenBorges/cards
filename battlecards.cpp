/* TOY PROGRAM CONCEPT: Battle Cards */
#pragma once
#include <string>
#include <iostream>
struct CombatStats {
  unsigned short atk, def, spd, intel, wis;
};
class Boopie {
  std::string m_name;
  CombatStats m_stats;
public:
  Boopie() = delete;

  Boopie(const std::string name, const CombatStats cs) : m_name(name), m_stats(cs) {};

  std::string name() const{ return m_name; }

  CombatStats stats() const{ return m_stats; } 
};
unsigned int accuracy  (const CombatStats& stats) {return (stats.atk*stats.spd)  >>6;};///100;}// atk+spd ==accuracy
unsigned int evasion   (const CombatStats& stats) {return (stats.def*stats.spd)  >>6;};///100;}// def+spd == evasion
unsigned int subterfuge(const CombatStats& stats) {return (stats.intel*stats.spd)>>6;};///100;}// intel+speed == security/stealing
unsigned int recover   (const CombatStats& stats) {return (stats.wis*stats.def)  >>6;};///100;}// wisdom+def == healing potency
unsigned int crit      (const CombatStats& stats) {return (stats.wis*stats.atk)  >>6 ;};///100;}// atk+wisdom == crit%
unsigned int reflex    (const CombatStats& stats) {return (stats.wis*stats.spd)  >>6 ;};///100;}// wisdom+spd == trap evasion

Boopie boopy{"Boopy", {99, 87, 78, 43, 38}};
Boopie levelee{"levelee", {9, 12, 11, 14, 10}};
Boopie lindalou{"lindalou", {9999, 9999, 9999, 9999, 9999}};
Boopie rollo{"rollo", {9999, 9999, 9999, 9999, 9999}};
Boopie noralun{"noralun", {9999, 9999, 9999, 9999, 9999}};
Boopie watish{"watish", {9999, 9999, 9999, 9999, 9999}};
Boopie zeenu{"zeenu", {9999, 9999, 9999, 9999, 9999}};
Boopie knimil{"knimil", {9999, 9999, 9999, 9999, 9999}};

int main (){
    std::cout <<accuracy(   boopy.stats())<<"\n"
              <<evasion(    boopy.stats())<<"\n"
              <<subterfuge( boopy.stats())<<"\n"
              <<recover(    boopy.stats())<<"\n"
              <<crit(       boopy.stats())<<"\n"
              <<reflex(     boopy.stats())<<"\n";

    
    return 0;
}