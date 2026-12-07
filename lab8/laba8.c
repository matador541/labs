#include <stdio.h>
#include <stdlib.h>
#include <time.h>



int** sozdat_matricu(int stroki, int stolbcy) {
    int** matrica = (int**)calloc(stroki, sizeof(int*));
    if (matrica == NULL) {
        printf("Ошибка выделения памяти для строк!\n");
        exit(1);
    }
    for (int i = 0; i < stroki; i++) {
        matrica[i] = (int*)calloc(stolbcy, sizeof(int));
        if (matrica[i] == NULL) {
            printf("Ошибка памяти для строки %d!\n", i);
            exit(1);
        }
    }
    return matrica;
}



void osvobodit_matricu(int** matrica, int stroki) {
    for (int i = 0; i < stroki; i++) {
        free(matrica[i]);
    }
    free(matrica);
}


void vyvesti_pole(int** vidimoe_pole, int stroki, int stolbcy) {
    printf("\033[H\033[J"); 


   
    printf("    ");
    for (int j = 0; j < stolbcy; j++) {
        printf("%2d ", j);
    }
    printf("\n    ");
    for (int j = 0; j < stolbcy; j++) {
        printf("---");
    }
    printf("\n");


    
    for (int i = 0; i < stroki; i++) {
        printf("%2d | ", i);
        for (int j = 0; j < stolbcy; j++) {
            if (vidimoe_pole[i][j] == '.' || vidimoe_pole[i][j] == 'F') {
                printf("%2c ", vidimoe_pole[i][j]); 
            } else {
                printf("%2d ", vidimoe_pole[i][j]); 
            }
        }
        printf("\n");
    }
}


void rasstavit_miny(int** skrytoe_pole, int stroki, int stolbcy, int count_min) {
    int rasstavleno = 0;
    while (rasstavleno < count_min) {
        int r = rand() % stroki;//строка
        int c = rand() % stolbcy;///столбец


        
        if (skrytoe_pole[r][c] != -1) {
            skrytoe_pole[r][c] = -1;
            rasstavleno++;
        }
    }
}


int count_min_vokrug(int** skrytoe_pole, int stroki, int stolbcy, int stroka, int stolbec) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {//смещение по строкам.столбцам
        for (int dc = -1; dc <= 1; dc++) {
            int nr = stroka + dr;
            int nc = stolbec + dc;


            
            if (nr >= 0 && nr < stroki && nc >= 0 && nc < stolbcy) {
                if (skrytoe_pole[nr][nc] == -1) {
                    count++;
                }
            }
        }
    }
    return count;
}



void obnovit_cifry(int** skrytoe_pole, int stroki, int stolbcy) {
    for (int i = 0; i < stroki; i++) {
        for (int j = 0; j < stolbcy; j++) {
            if (skrytoe_pole[i][j] != -1) {
                skrytoe_pole[i][j] = count_min_vokrug(skrytoe_pole, stroki, stolbcy, i, j);
            }
        }
    }
}
int main() {
    int stroki, stolbcy, count_min;
    srand(time(NULL)); 


    printf("=== САПЁР НА 4  ===\n");
    printf("Введите количество строк: ");
    scanf("%d", &stroki);
    printf("Введите количество столбцов: ");
    scanf("%d", &stolbcy);
    printf("Введите количество мин: ");
    scanf("%d", &count_min);


    
    if (count_min >= stroki * stolbcy) {
        printf("Ошибка: Мин слишком много!\n");
        return 1;
    }


    
    int** skrytoe_pole = sozdat_matricu(stroki, stolbcy);
    int** vidimoe_pole = sozdat_matricu(stroki, stolbcy);


    
    for (int i = 0; i < stroki; i++) {
        for (int j = 0; j < stolbcy; j++) {
            vidimoe_pole[i][j] = '.';
        }
    }


    
    rasstavit_miny(skrytoe_pole, stroki, stolbcy, count_min);
    obnovit_cifry(skrytoe_pole, stroki, stolbcy);


    int konec_igry = 0;
    int otkryto_kletok = 0;
    int nuzhno_otkryt = (stroki * stolbcy) - count_min; 


   
    while (konec_igry == 0) {
        vyvesti_pole(vidimoe_pole, stroki, stolbcy);


        char dejstvie;
        int s, st;
        printf("\nВведите команду (o - открыть, f - флаг) и координаты строки и столбца (пример: o 2 3): ");
        if (scanf(" %c %d %d", &dejstvie, &s, &st) != 3) {
            printf("Неверный формат ввода! Нажмите Enter...");
            getchar(); getchar();
            continue;
        }


        
        if (s < 0 || s >= stroki || st < 0 || st >= stolbcy) {
        printf("Координаты вне поля! Нажмите Enter...");
            getchar(); getchar();
            continue;
        }


       
        if (dejstvie == 'f') {
            if (vidimoe_pole[s][st] == '.') {
                vidimoe_pole[s][st] = 'F';
            } else if (vidimoe_pole[s][st] == 'F') {
                vidimoe_pole[s][st] = '.';
            }
        } 
        else if (dejstvie == 'o') {
            if (vidimoe_pole[s][st] != '.') {
                printf("Клетка уже открыта или на ней флаг! Нажмите Enter...");
                getchar(); getchar();
                continue;
            }


            if (skrytoe_pole[s][st] == -1) {
                konec_igry = 1; 
            } else {
                vidimoe_pole[s][st] = skrytoe_pole[s][st]; 
                otkryto_kletok++; 



                if (otkryto_kletok == nuzhno_otkryt) {
                    konec_igry = 2;  
                }
            }
        }
    }




    vyvesti_pole(skrytoe_pole, stroki, stolbcy);


    if (konec_igry == 1) {
        printf("\n💥 БУМ! Вы подорвались на мине. Игра окончена.\n");
    } else if (konec_igry == 2) {
        printf("\n🎉 ПОЗДРАВЛЯЕМ! Вы успешно открыли все %d безопасных клеток и победили!\n", nuzhno_otkryt);
    }




    osvobodit_matricu(skrytoe_pole, stroki);
    osvobodit_matricu(vidimoe_pole, stroki);


    return 0;
}
