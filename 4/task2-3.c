#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int creMonster(int num) {
    struct Monster {
        char name[50];
        int level;
        int health;
        int attack;
        int defense;
    };
    struct Monster* monster = (struct Monster*)malloc(sizeof(struct Monster) * num);
    if (monster == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    int n = 0;

    for (int i = 0; i < num; i++) {
        sprintf(monster[i].name, "Monster%d", i + 1);
        monster[i].level = rand() % 100 + 1;  // 1~100
        if (monster[i].level < 10) {
            n = 100;
        } else if (monster[i].level < 20) {
            n = 200;
        } else if (monster[i].level < 30) {
            n = 300;
        } else if (monster[i].level < 40) {
            n = 400;
        } else if (monster[i].level < 50) {
            n = 500;
        } else if (monster[i].level < 60) {
            n = 600;
        } else if (monster[i].level < 70) {
            n = 700;
        } else if (monster[i].level < 80) {
            n = 800;
        } else if (monster[i].level < 90) {
            n = 900;
        } else {
            n = 1000;
        }
        monster[i].health = rand() % n + 1;
        monster[i].attack = rand() % n + 1;
        monster[i].defense = rand() % n + 1;

        printf("Name: %s, Level: %d, Health: %d, Attack: %d, Defense: %d\n", monster[i].name, monster[i].level, monster[i].health, monster[i].attack,
               monster[i].defense);
    }

    free(monster);
    return 0;
}

int main() {
    srand(time(NULL));
    rand();
    int num;
    printf("Enter the number of monsters to create: ");
    scanf("%d", &num);
    creMonster(num);
    return 0;
}