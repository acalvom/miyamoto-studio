#include "game.h"
int main(int argc,char** argv) {
    bool plain=argc>1 && std::string(argv[1])=="--plain";
    Game g;
    std::string choice;
    while(true) {
        if(!plain) std::cout << "\033[2J\033[H\033[1;33m";
        std::cout << "+==========================================+\n" << title() << '\n';
        if(!plain) std::cout << "\033[0m\033[32m";
        std::cout << g.hero->name() << " " << bar(g.player.hp,g.player.maxHp) << " " << g.player.hp << "/" << g.player.maxHp << '\n';
        if(!plain) std::cout << "\033[31m";
        std::cout << g.enemy->name() << " " << bar(g.enemy->hp,g.enemy->maxHp) << " " << g.enemy->hp << "/" << g.enemy->maxHp << '\n';
        if(!plain) std::cout << "\033[0m";
        std::cout << "Oro: " << g.player.gold << " | Pociones: " << g.player.potions << " | Nivel: " << g.player.level << "\n--------------------------------------------\n" << g.message << "\n--------------------------------------------\n";
        if(g.player.hp<=0){std::cout << "GAME OVER\n";break;}
        std::cout << "1. Atacar     2. Defender\n3. Pocion     4. Especial\n5. Inventario 6. Estadisticas\n7. Encuentro  0. Salir\n> " << std::flush;
        if(!std::getline(std::cin,choice) || choice=="0") break;
        if(choice=="1"){attack(g); enemyTurn(g);}
        else if(choice=="2"){defend(g); enemyTurn(g);}
        else if(choice=="3") heal(g);
        else if(choice=="4"){special(g); enemyTurn(g);}
        else if(choice=="5") inventory(g);
        else if(choice=="6") statistics(g);
        else if(choice=="7") nextEnemy(g);
        else g.message="Opcion no valida";
        loot(g); levelUp(g);
    }
}
