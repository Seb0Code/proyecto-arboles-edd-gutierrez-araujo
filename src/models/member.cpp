#include "member.hpp"

//Constructor por defecto (Para inicializar nodos vacios)

Member::Member(){
    this->id = -1; //(Simboliza un nodo vacio, si tiene -1 como id sabemos eso)
    this->name = "";
    this->last_name = "";
    this->gender = ' ';
    this->age = 0;
    this->id_boss = -1;
    this->is_dead = false;
    this->in_jail = false;
    this->was_boss = false;
    this->is_boss = false;
}

//Constructor con parametros

Member::Member(int id, const std::string& name, const std::string& last_name, char gender, short int age, int id_boss, bool is_dead, bool in_jail,
bool was_boss, bool is_boss){
    this->id = id;
    this->name = name;
    this->last_name = last_name;
    this->gender = gender;
    this->age = age;
    this->id_boss = id_boss;
    this->is_dead = is_dead;
    this->in_jail = in_jail;
    this->was_boss = was_boss;
    this->is_boss = is_boss;

}

//Getters

int Member::getId() const{
    return this->id;
}

std::string Member::getName() const{
    return this->name;
}

std::string Member::getLastName() const{
    return this->last_name;
}

char Member::getGender() const {
    return this->gender;
}

short int Member::getAge() const{
    return this->age;
}

int Member::getIdBoss() const{
    return this->id_boss;
}

bool Member::isDead() const{
    return this->is_dead;
}

bool Member::inJail() const{
    return this->in_jail;
}

bool Member::wasBoss() const{
    return this->was_boss;
}

bool Member::isBoss() const{
    return this->is_boss;
}

//Setters (Sin  validaciones (Antes de usar estos setters ya se valida en otro archivo))

void Member::setId(int id){
this->id = id;
}

void Member::setName(const std::string& name){
    this->name = name;
}

void Member::setLastName(const std::string& ln){
    this->last_name = ln;
}

void Member::setGender(char g){
this->gender = g;
}

void Member::setAge(short int age){
this->age = age;
}

void Member::setIdBoss(int id){
    this->id_boss = id;
}

void Member::setIsDead(bool isdead){
this->is_dead = isdead;
}

void Member::setInJail(bool injail){
    this->in_jail = injail;
}

void Member::setWasBoss(bool wasboss){
    this->was_boss = wasboss;
}

void Member::setIsBoss(bool isboss){
    this->is_boss = isboss;
}