#ifndef MEMBER_HPP
#define MEMBER_HPP
#include <string>
using namespace std;

class Member {
private: 
int id;
string name;
string last_name;
char gender;
short int age;
int id_boss;
bool is_dead;
bool in_jail;
bool was_boss;
bool is_boss;

//Constructor
public:
Member();
Member(int id, string name, string last_name, char gender, short int age, int id_boss, bool is_dead, bool in_jail,
bool was_boss, bool is_boss);

//Getters

int getId() const;
string getName() const;
string getLastName() const;
char getGender() const;
short int getAge() const;
int getIdBoss() const;
bool isDead() const;
bool inJail() const;
bool wasBoss() const;
bool isBoss() const;

//Setters

void setId(int id);
void setName(string name);
void setLastName(string last_name);
void setGender(char gender);
void setAge(short int age);
void setIdBoss(int id_boss);
void setIsDead(bool is_dead);
void setInJail(bool in_jail);
void setWasBoss(bool was_boss);
void setIsBoss(bool is_boss);



};































#endif