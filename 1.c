#include <stdio.h>
#include <string.h>

struct Player
{
    char name[12];
    int age;
};

int main(){
    

    struct Player player1;
    struct Player player2;

    strcpy(player1.name, "BRO");
    player1.age = 18;

    strcpy(player2.name, "Wakin");
    player2.age = 20;


    printf("%s\n", player1.name);
    printf("%d\n", player1.age);

    printf("%s\n", player2.name);
    printf("%d", player2.age);

    return 0;
}
