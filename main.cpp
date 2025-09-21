#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

struct Weapon {
    string name;
    int damage;
    string type;
};

struct Stats {
    int strength;
    int agility;
    int endurance;
};

struct ClassLevel {
    string name;
    int hpPerLevel;
};

struct Character {
    string nameClass;
    vector<ClassLevel> levels;
    Stats stats;
    int maxHP;
    int currentHP;
    Weapon weapon;
    int totalLevel = 1;
};

struct Monster {
    string name;
    int hp;
    Weapon weapon;
    Stats stats;
    string special;
};

int rnd(int a,int b){return a + rand() % (b - a + 1);}

void printWeapon(const Weapon &w){
    cout << w.name << " (урон " << w.damage << ", тип: " << w.type << ")";
}

Weapon randomWeapon(){
    vector<Weapon> w = {
        {"Меч",3,"Рубящий"},
        {"Дубина",3,"Дробящий"},
        {"Кинжал",2,"Колющий"},
        {"Топор",4,"Рубящий"},
        {"Копье",3,"Колющий"},
        {"Легендарный Меч",10,"Рубящий"}
    };
    return w[rnd(0,(int)w.size()-1)];
}

Monster randomMonster(){
    vector<Monster> m = {
        {"Гоблин",5,{"Кинжал",2,"Колющий"},{1,1,1},""},
        {"Скелет",10,{"Дубина",2,"Дробящий"},{2,2,1},"Слабость к дробящему"},
        {"Слайм",8,{"Копье",1,"Колющий"},{3,1,2},"Иммун к рубящему"},
        {"Призрак",6,{"Меч",3,"Рубящий"},{1,3,1},"Скрытая атака"},
        {"Голем",10,{"Топор",1,"Рубящий"},{3,1,3},"Каменная кожа"},
        {"Дракон",20,{"Легендарный Меч",4,"Рубящий"},{3,3,3},"Огненное дыхание"}
    };
    return m[rnd(0,(int)m.size()-1)];
}

Character createCharacter(){
    Character c;
    c.stats = {rnd(1,3),rnd(1,3),rnd(1,3)};
    cout<<"Выберите класс: 1) Разбойник 2) Воин 3) Варвар\n";
    int ch;cin>>ch;
    if(ch==1){c.nameClass="Разбойник";c.weapon={"Кинжал",2,"Колющий"};c.levels.push_back({"Разбойник",4});}
    else if(ch==2){c.nameClass="Воин";c.weapon={"Меч",3,"Рубящий"};c.levels.push_back({"Воин",5});}
    else {c.nameClass="Варвар";c.weapon={"Дубина",3,"Дробящий"};c.levels.push_back({"Варвар",6});}
    c.maxHP = c.levels[0].hpPerLevel + c.stats.endurance;
    c.currentHP = c.maxHP;
    return c;
}

bool attack(Character &att, Character &def, bool isMonster){
    int range = att.stats.agility + def.stats.agility;
    int hit = rnd(1,range);
    if(hit <= def.stats.agility){
        cout<<(isMonster?"Монстр":"Вы")<<" промахнулись!\n";
        return false;
    }
    int dmg = att.weapon.damage + att.stats.strength;
    def.currentHP -= dmg;
    cout<<(isMonster?"Монстр":"Вы")<<" нанесли "<<dmg<<" урона ("<<def.currentHP<<" HP осталось)\n";
    return def.currentHP<=0;
}

bool battle(Character &player, Monster mon){
    cout<<"\n=== Бой с "<<mon.name<<" ===\n";
    int pAg = player.stats.agility, mAg = mon.stats.agility;
    Character monsterChar;
    monsterChar.nameClass=mon.name;
    monsterChar.weapon=mon.weapon;
    monsterChar.stats=mon.stats;
    monsterChar.maxHP = mon.hp;
    monsterChar.currentHP = mon.hp;
    bool playerTurn = (pAg >= mAg);
    while(player.currentHP>0 && monsterChar.currentHP>0){
        if(playerTurn){
            if(attack(player,monsterChar,false)) return true;
        }else{
            if(attack(monsterChar,player,true)) return false;
        }
        playerTurn=!playerTurn;
    }
    return player.currentHP>0;
}

void levelUp(Character &c){
    if(c.totalLevel>=3) return;
    cout<<"Повышение уровня! Выберите класс (1 Разбойник / 2 Воин / 3 Варвар): ";
    int ch;cin>>ch;
    if(ch==1){c.levels.push_back({"Разбойник",4});}
    else if(ch==2){c.levels.push_back({"Воин",5});}
    else {c.levels.push_back({"Варвар",6});}
    c.totalLevel++;
    c.maxHP += c.levels.back().hpPerLevel + c.stats.endurance;
}

int main(){
    srand((unsigned)time(0));
    while(true){
        Character player = createCharacter();
        int winStreak=0;
        while(true){
            Monster mon = randomMonster();
            player.currentHP = player.maxHP;
            if(battle(player,mon)){
                cout<<"Вы победили "<<mon.name<<"!\n";
                winStreak++;
                if(winStreak>=5){cout<<"Поздравляем! Игра пройдена.\n"; return 0;}
                levelUp(player);
                cout<<"Хотите сменить оружие на трофейное?\n1 - Да, 2 - Нет\n";
                int ch;cin>>ch;
                if(ch==1) player.weapon = mon.weapon;
            }else{
                cout<<"Вы погибли. Попробуйте снова.\n";
                break;
            }
        }
    }
    return 0;
}
