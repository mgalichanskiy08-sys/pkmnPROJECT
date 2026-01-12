#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
/* самый лучший покемон для тестирования :
67 WishIKnew 1000 1000 1000 1000 1000 1000 100 100 C# 6 7 449 402 53 407
*/
using namespace std;
struct Pokemon {
    int id;
    string name;
    int hp, atk, def, spAtk, spDef, speed, ev, acc;
    string visual;
    int type1, type2;
    int move1, move2, move3, move4;
};

struct Move {
    int id;
    string name;
    int type, cat, pwr, acc, prio, effID, effPerc, propID, pp, crit;
};

struct UsePokemon {
    Pokemon data;
    int currentHP;
    int currentPP1;
    int currentPP2;
    int currentPP3;
    int currentPP4;
    bool Alive;
};

string findMoveName(int id, const vector<Move>& allMoves) {
    for (const auto& m : allMoves) {
        if (m.id == id) return m.name;
    }
    return "Unknown_Move";
}
const Move& findMoveID(int id, const vector<Move>& movesList) {
    for (const auto& m : movesList) {
        if (m.id == id) return m;
    }
    return movesList[0];
}
int getMovePP(int moveID, const vector<Move>& movesList) {
    for (const auto& m : movesList) {
        if (m.id == moveID) return m.pp;
    }
    return 0;
}

int damageformula(UsePokemon& attacker, UsePokemon& defender, const Move& m, float tabloE[19][19]) { //ТУТ УРОН !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    if ((rand() % 100) > m.acc) {
        return 0;
    }
    float damage = 0;
    if (m.cat == 1) {
        damage = (22.0 * m.pwr * (static_cast<float>(attacker.data.atk) / defender.data.def)) / 50.0 + 2;
    }
    else if (m.cat == 2) {
        damage = (22.0 * m.pwr * (static_cast<float>(attacker.data.spAtk) / defender.data.spDef)) / 50.0 + 2;
    }
    if (m.type == attacker.data.type1 || m.type == attacker.data.type2) {
        damage *= 1.5;
    }
    if ((rand() % 100) <= m.crit) {
        damage *= 1.5;
    }
    damage = damage * ((100 - (rand() % 16)) / 100.0);

    //сюда новые модификаторы _______________________________________________________

    damage *= tabloE[m.type][defender.data.type1];
    if (defender.data.type2 != 0) {
        damage *= tabloE[m.type][defender.data.type2];
    }

    return static_cast<int>(damage);
}

void pkdx(const vector<Pokemon>& pokedex, const vector<Move>& movesList, vector<UsePokemon>& myTeam) {
    int nowID = 0;
    char choice = ' ';
    cout << "----------------" << endl;
    cout << "--- ПОКЕДЕКС ---" << endl;
    cout << "----------------" << endl;
    while (choice != 'x' && choice != 'X') {
        cout << endl;
        cout << "     " << pokedex[nowID].visual << endl;
        cout << "Номер " << pokedex[nowID].id << "  " << pokedex[nowID].name << endl;
        cout << "здоровье: " << pokedex[nowID].hp << endl;
        cout << "атака: " << pokedex[nowID].atk << endl;
        cout << "защита: " << pokedex[nowID].def << endl;
        cout << "специальная атака: " << pokedex[nowID].spAtk << endl;
        cout << "специальная защита: " << pokedex[nowID].spDef << endl;
        cout << "скорость: " << pokedex[nowID].speed << endl;
        cout << "умеет: " << findMoveName(pokedex[nowID].move1, movesList) << " " << findMoveName(pokedex[nowID].move2, movesList) << " " << findMoveName(pokedex[nowID].move3, movesList) << " " << findMoveName(pokedex[nowID].move4, movesList) << " " << endl;
        cout << "----------------" << endl;
        cout << "W - Следующий покемон" << endl;
        cout << "X - Выйти в меню" << endl;
        cout << "1 - Поставить покемона на 1 слот" << endl;
        cout << "2 - Поставить покемона на 2 слот" << endl;
        cout << "Выбор: ";
        cin >> choice;

        if (choice == 'w' || choice == 'W') {
            nowID = (nowID + 1) % pokedex.size();
        }
        else if (choice == '1') {
            myTeam[1].data = pokedex[nowID];
            myTeam[1].currentHP = pokedex[nowID].hp;
            myTeam[1].Alive = true;
            myTeam[1].currentPP1 = getMovePP(myTeam[1].data.move1, movesList);
            myTeam[1].currentPP2 = getMovePP(myTeam[1].data.move2, movesList);
            myTeam[1].currentPP3 = getMovePP(myTeam[1].data.move3, movesList);
            myTeam[1].currentPP4 = getMovePP(myTeam[1].data.move4, movesList);
        }
        else if (choice == '2') {
            myTeam[2].data = pokedex[nowID];
            myTeam[2].currentHP = pokedex[nowID].hp;
            myTeam[2].Alive = true;
            myTeam[2].currentPP1 = getMovePP(myTeam[2].data.move1, movesList);
            myTeam[2].currentPP2 = getMovePP(myTeam[2].data.move2, movesList);
            myTeam[2].currentPP3 = getMovePP(myTeam[2].data.move3, movesList);
            myTeam[2].currentPP4 = getMovePP(myTeam[2].data.move4, movesList);
        }
    }
}

void duelingnow(vector<UsePokemon>& myTeam, vector<UsePokemon>& botTeam, const vector<Move>& movesList, float tabloE[19][19]) {
    char action = 'z';
    bool moveWork = false;
    int activeSlot = 1;
    int botActiveSlot = 1;
    int myprio = 0; //определяет порядок ходов
    int botprio = 0;
    int botChoice = 1;
    while ((myTeam[1].Alive || myTeam[2].Alive) && (botTeam[1].Alive || botTeam[2].Alive)) {
        moveWork = false;
        myprio = 0;
        botprio = 0;
        cout << "------------------------------------------------------" << endl;
        cout << "                                   " << botTeam[0].data.name << " " << botTeam[0].currentHP << "/" << botTeam[0].data.hp << "HP" << endl;
        cout << "                                   " << botTeam[0].data.visual << endl;
        cout << endl; // Пустая строка
        cout << myTeam[0].data.visual << endl;
        cout << myTeam[0].data.name << " " << myTeam[0].currentHP << "/" << myTeam[0].data.hp << "HP" << endl;
        cout << "______________________________________________________" << endl;
        cout << "[1] " << left << setw(15) << findMoveName(myTeam[0].data.move1, movesList) << " PP: " << myTeam[0].currentPP1 << endl;
        cout << "[2] " << left << setw(15) << findMoveName(myTeam[0].data.move2, movesList) << " PP: " << myTeam[0].currentPP2 << endl;
        cout << "[3] " << left << setw(15) << findMoveName(myTeam[0].data.move3, movesList) << " PP: " << myTeam[0].currentPP3 << endl;
        cout << "[4] " << left << setw(15) << findMoveName(myTeam[0].data.move4, movesList) << " PP: " << myTeam[0].currentPP4 << endl;
        cout << "[S] Смена покемона" << endl;

        while (moveWork == false) {
            cin >> action;
            if (action == 's' || action == 'S') {
                moveWork = true;
            }
            if (action == '1' && myTeam[0].currentPP1 > 0) moveWork = true;
            if (action == '2' && myTeam[0].currentPP2 > 0) moveWork = true;
            if (action == '3' && myTeam[0].currentPP3 > 0) moveWork = true;
            if (action == '4' && myTeam[0].currentPP4 > 0) moveWork = true;
        }
        botChoice = rand() % 4 + 1;
        if (botTeam[0].data.speed > myTeam[0].data.speed) {
            botprio++;
        }
        else {
            myprio++;
        }
        if (action == 's' || action == 'S') {
            myprio = myprio + 100;
            char nextSlot;
            cout << endl << "Выберите покемона (1 или 2): ";
            cin >> nextSlot;
            cin.ignore(10000, '\n');
            int idint = nextSlot - '0';
            if ((nextSlot == '1' || nextSlot == '2') && myTeam[idint].Alive) {
                myTeam[activeSlot] = myTeam[0];
                activeSlot = idint;
                myTeam[0] = myTeam[activeSlot];
            }
            else {
                cout << endl << "Смена не сработала" << endl;
            }
        }

        if (myprio >= botprio) {                           //порядок ходов
            if (action != 's' && action != 'S') {
                int mID = 0;
                if (action == '1' && myTeam[0].currentPP1 > 0) { mID = myTeam[0].data.move1; myTeam[0].currentPP1--; }
                else if (action == '2' && myTeam[0].currentPP2 > 0) { mID = myTeam[0].data.move2; myTeam[0].currentPP2--; }
                else if (action == '3' && myTeam[0].currentPP3 > 0) { mID = myTeam[0].data.move3; myTeam[0].currentPP3--; }
                else if (action == '4' && myTeam[0].currentPP4 > 0) { mID = myTeam[0].data.move4; myTeam[0].currentPP4--; }
                else if (action >= '1' && action <= '4') {
                    mID = 0;
                }

                if (mID != 0) {
                    const Move& m = findMoveID(mID, movesList);
                    int dmg = damageformula(myTeam[0], botTeam[0], m, tabloE);
                    botTeam[0].currentHP -= dmg;
                    if (botTeam[0].currentHP <= 0) {
                        botTeam[0].currentHP = 0;
                        botTeam[0].Alive = false;
                        botTeam[botActiveSlot].Alive = false;
                        goto end_turn;
                    }
                }
                else {
                    cout << " Атака закончилась " << endl;
                }
            }
            int bmID;
            if (botChoice == 1) {
                bmID = botTeam[0].data.move1;
            }
            else if (botChoice == 2) {
                bmID = botTeam[0].data.move2;
            }
            else if (botChoice == 3) {
                bmID = botTeam[0].data.move3;
            }
            else {
                bmID = botTeam[0].data.move4;
            }
            const Move& bm = findMoveID(bmID, movesList);
            int bdmg = damageformula(botTeam[0], myTeam[0], bm, tabloE);
            myTeam[0].currentHP -= bdmg;

            if (myTeam[0].currentHP <= 0) {
                myTeam[0].currentHP = 0;
                myTeam[0].Alive = false;
                myTeam[activeSlot].Alive = false;
            }
        }
        else { //                            враг быстрее
            const Move& bm = findMoveID(botTeam[0].data.move1, movesList);
            int botdmg = damageformula(botTeam[0], myTeam[0], bm, tabloE) * (0.8);
            myTeam[0].currentHP -= botdmg;
            if (myTeam[0].currentHP <= 0) {
                myTeam[0].currentHP = 0;
                myTeam[0].Alive = false;
                myTeam[activeSlot].Alive = false;
                goto end_turn;
            }

            if (action != 's' && action != 'S') {
                int mID = 0;
                if (action == '1' && myTeam[0].currentPP1 > 0) { mID = myTeam[0].data.move1; myTeam[0].currentPP1--; }
                else if (action == '2' && myTeam[0].currentPP2 > 0) { mID = myTeam[0].data.move2; myTeam[0].currentPP2--; }
                else if (action == '3' && myTeam[0].currentPP3 > 0) { mID = myTeam[0].data.move3; myTeam[0].currentPP3--; }
                else if (action == '4' && myTeam[0].currentPP4 > 0) { mID = myTeam[0].data.move4; myTeam[0].currentPP4--; }
                else if (action >= '1' && action <= '4') {
                    mID = 0;
                }
                if (mID != 0) {
                    const Move& m = findMoveID(mID, movesList);
                    int dmg = damageformula(myTeam[0], botTeam[0], m, tabloE);
                    botTeam[0].currentHP -= dmg;
                    if (botTeam[0].currentHP <= 0) {
                        botTeam[0].currentHP = 0;
                        botTeam[0].Alive = false;
                        botTeam[botActiveSlot].Alive = false;
                    }
                }
            }
        }
    end_turn:
        if (!botTeam[0].Alive) {
            if (botActiveSlot == 1 && botTeam[2].Alive) {
                botActiveSlot = 2;
                botTeam[0] = botTeam[2];
            }
            else {
                cout << "Победа!" << endl;
            }
        }
        if (!myTeam[0].Alive) {
            if (myTeam[1].Alive || myTeam[2].Alive) {
                char nextS; // Используем char
                cout << endl << "Покемон пал, сменить на: " << endl;
                bool inteam = false;
                while (inteam == false) {
                    cin >> nextS;
                    cin.ignore(10000, '\n');
                    int idx = nextS - '0';
                    if ((nextS == '1' || nextS == '2') && myTeam[idx].Alive) {
                        activeSlot = idx;
                        myTeam[0] = myTeam[activeSlot];
                        inteam = true;
                    }
                    else {
                        cout << endl << "Его нет: " << endl;
                    }
                }
            }
            else {
                cout << "Поражение." << endl;
            }
        }
    }
}

int main()
{
    srand(time(0));
    vector<Move> movesList; //список атак загрузка
    ifstream movesFile("movesLIST.txt");
    Move tempMove;
    while (movesFile >> tempMove.id >> tempMove.name >> tempMove.type >> tempMove.cat >> tempMove.pwr >> tempMove.acc >> tempMove.prio >> tempMove.effID >> tempMove.effPerc >> tempMove.propID >> tempMove.pp >> tempMove.crit) {
        movesList.push_back(tempMove);
    }
    movesFile.close();

    vector<UsePokemon> myTeam(3);
    myTeam[0].data.id = 0;
    myTeam[1].data.id = 0;
    myTeam[2].data.id = 0;

    vector<UsePokemon> botTeam(3);
    botTeam[0].data.id = 0;
    botTeam[1].data.id = 0;
    botTeam[2].data.id = 0;


    vector<Pokemon> pokedex;

    ifstream file("pokemonLIST.txt");

    float tabloE[19][19]; //загрузка таблицы уязов1
    for (int i = 1; i < 19; i++) {
        for (int j = 1; j < 19; j++) {
            tabloE[i][j] = 1;
        }
    }
    int tipatk, tipprot;
    float tipmod;
    ifstream tablisa("typex.txt"); //загрузка таблицы уязов1
    while (tablisa >> tipatk >> tipprot >> tipmod) {
        tabloE[tipatk][tipprot] = tipmod;
    }
    Pokemon p;
    while (file >> p.id >> p.name >> p.hp >> p.atk >> p.def >> p.spAtk >> p.spDef >> p.speed >> p.ev >> p.acc >> p.visual >> p.type1 >> p.type2 >> p.move1 >> p.move2 >> p.move3 >> p.move4) {
        pokedex.push_back(p);
    }
    file.close();
    char el = ' ';
    while (el != '4') {
        el = 100;
        cout << endl;
        cout << "###  ###  # #  ###  #   #  ###  #   #  (R)" << endl;
        cout << "# #  # #  # #  #    ## ##  # #  ##  #" << endl;
        cout << "###  # #  ##   ###  # # #  # #  # # #" << endl;
        cout << "#    # #  # #  #    # # #  # #  #  ##" << endl;
        cout << "#    ###  # #  ###  # # #  ###  #   #  pgu" << endl << "__________________________________________" << endl << endl;
        cout << "[1] Начать игру" << endl << "[2] Список покемонов" << endl << "[3] Информация" << endl << "[4] Выход" << endl;
        cout << endl << "Нажмите: ";
        cin >> el;
        if (el == '2') {
            pkdx(pokedex, movesList, myTeam);
            cout << endl;
        }
        if (el == '1') {
            if (myTeam[1].data.id == 0 || myTeam[2].data.id == 0) {
                cout << "Для начала соберите команду в разделе 2" << endl << endl;
            }
            else {
                for (int i = 1; i <= 2; i++) {
                    myTeam[i].currentHP = myTeam[i].data.hp;
                    myTeam[i].Alive = true;
                    myTeam[i].currentPP1 = getMovePP(myTeam[i].data.move1, movesList);
                    myTeam[i].currentPP2 = getMovePP(myTeam[i].data.move2, movesList);
                    myTeam[i].currentPP3 = getMovePP(myTeam[i].data.move3, movesList);
                    myTeam[i].currentPP4 = getMovePP(myTeam[i].data.move4, movesList);
                }
                for (int i = 1; i < 3; i++) {
                    int r = rand() % pokedex.size();
                    botTeam[i].data = pokedex[r];
                    botTeam[i].currentHP = pokedex[r].hp;
                    botTeam[i].Alive = true;
                    botTeam[i].currentPP1 = getMovePP(botTeam[i].data.move1, movesList);
                    botTeam[i].currentPP2 = getMovePP(botTeam[i].data.move2, movesList);
                    botTeam[i].currentPP3 = getMovePP(botTeam[i].data.move3, movesList);
                    botTeam[i].currentPP4 = getMovePP(botTeam[i].data.move4, movesList);
                }
                myTeam[0] = myTeam[1];
                botTeam[0] = botTeam[1];
                duelingnow(myTeam, botTeam, movesList, tabloE);
                /*cout << myTeam[1].data.name << endl;
                cout << myTeam[2].data.name << endl << endl;
                cout << "команла противника: " << botTeam[1].data.name << " " << botTeam[2].data.name<<endl<<endl;*/
            }
        }
        if (el == '3') {
            cout << endl << "Информация взята с сайта bulbagarden.net " << endl << " сделано как проект по языку программирования С++ ПГНИУ" << endl << endl;
        }
    }
}
