#include <unistd.h>

int main(){

    for(int i = 1; i <= 9; i++){
        write(1, &i, sizeof(int));
    }

    return 0;
}
