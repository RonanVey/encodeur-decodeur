#include <stdio.h>
#include <string.h>
#include "dif.h"
#include <time.h>

void print_help(const char *argv){
    fprintf(stderr,
        "Usage : \n"
        "%s <option> <fichier> \n"
        "Option:\n"
        " -e <input.pnm> \n"
        " -d <input.dif> \n"
        " -h Affiche message aide\n"
        " -t affiche la mesure de temps\n"
        " -v Mode verbeux\n",
            argv);
    
}

int main(int argc, char **argv) {
    int verbeux = 0;
    int mode = 0;
    char *f = NULL;
    int help = 0;
    int t = 0;
    for (int i = 0 ; i < argc ; i++){
        if (strcmp(argv[i],"-v")==0){
            verbeux =1;
        }else if (strcmp(argv[i],"-e")==0){
            mode = 1;
        }else if (strcmp(argv[i],"-d")==0){
            mode = 2;
        }else if (strcmp(argv[i],"-h")==0){
            help = 1;
        }else if (strcmp(argv[i],"-t")==0){
            t=1;
        }
        else {
            f = argv[i];
        }
    }
    if (help == 1){
        print_help(argv[0]);
        return 0;
    }
    if (mode == 1 && f!=NULL){
        clock_t begin = clock();
        int result = pnmtodif(f,"image.dif",verbeux);
        clock_t end = clock();
        unsigned long millis = (end - begin) *1000/CLOCKS_PER_SEC;
        if (t==1 && result == 0){
            printf("La fonction a pris %ld ms\n",millis);
        }
    }else if (mode == 2 && f!=NULL){
        clock_t begin = clock();
        int result =diftopnm(f,"image.pnm",verbeux);
        clock_t end = clock();
        
        unsigned long millis = (end - begin) *1000/CLOCKS_PER_SEC;
        if (t==1 && result ==0){
            printf("La fonction a pris %ld ms\n",millis);
        }
        system("display image.pnm");
    }else {

    }


    return 0;
}