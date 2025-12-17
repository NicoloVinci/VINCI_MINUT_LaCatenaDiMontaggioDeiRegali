#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    int max = 20, min = 1;
    srand(time(NULL));
    int fileDescriptor1[2];
    if (pipe(fileDescriptor1) == -1) {
        perror("pipe");
        exit(-1);
    }
    int fileDescriptor2[2];
    if (pipe(fileDescriptor2) == -1) {
        perror("pipe");
        exit(-1);
    }
    pid_t Elfo1;
    if ((Elfo1 = fork()) == -1) {
        perror("fork");
        exit(-2);
    }
    if (Elfo1 == 0) {
        pid_t Elfo2;
        if ((Elfo2 = fork()) == -1) {
            perror("fork");
            exit(-2);
        }
        if (Elfo2 == 0) {
            close(fileDescriptor1[0]);
            close(fileDescriptor1[1]);
            close(fileDescriptor2[1]);
            int giocattoliFinali[10];
            ssize_t n = read(fileDescriptor2[0], giocattoliFinali, sizeof(giocattoliFinali));
            if (n != sizeof(giocattoliFinali)) {
                perror("read B->C");
                exit(1);
            }
            int pesoTotale = 0, numeroGiocattoli = 0;
            for (int i = 0; i < 10; i++) {
                if (giocattoliFinali[i] > 0) {
                    pesoTotale += giocattoliFinali[i];
                    numeroGiocattoli++;
                }
            }
            printf("Elfo C: Peso totale della slitta: %d kg con %d giocattoli\n", pesoTotale, numeroGiocattoli);
            close(fileDescriptor2[0]);
        } else {
            close(fileDescriptor1[1]);
            close(fileDescriptor2[0]);
            int giocattoli[10];
            ssize_t n = read(fileDescriptor1[0], giocattoli, sizeof(giocattoli));
            if (n != sizeof(giocattoli)) {
                perror("read A->B");
                exit(1);
            }
            int giocattoliFiltrati[10];
            for (int i = 0; i < 10; i++) {
                if (giocattoli[i] <= 15) {
                    giocattoliFiltrati[i] = giocattoli[i];
                    printf("Elfo B: Giocattolo %d entro i 15kg, inoltro.\n", i + 1);
                } else {
                    printf("Elfo B: Giocattolo %d troppo pesante, scarto.\n", i + 1);
                    giocattoliFiltrati[i] = -1;
                }
            }
            close(fileDescriptor1[0]);
            ssize_t m = write(fileDescriptor2[1], giocattoliFiltrati, sizeof(giocattoliFiltrati));
            if (m != sizeof(giocattoliFiltrati)) {
                perror("write B->C");
                exit(1);
            }
            close(fileDescriptor2[1]);
            wait(NULL);
        }
    } else {
        close(fileDescriptor1[0]);
        close(fileDescriptor2[0]);
        close(fileDescriptor2[1]);
        int array[10];
        for (int i = 0; i < 10; i++) {
            array[i] = rand() % (max - min + 1) + min;
            printf("Elfo A: invio giocattolo da %d kg\n", array[i]);
        }
        ssize_t m = write(fileDescriptor1[1], array, sizeof(array));
        if (m != sizeof(array)) {
            perror("write A->B");
            exit(1);
        }
        close(fileDescriptor1[1]);
        wait(NULL);
    }
    return 0;
}