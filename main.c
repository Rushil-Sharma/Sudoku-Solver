/* Example sudoku input:
                            5 3 0 0 7 0 0 0 0 
                            6 0 0 1 9 5 0 0 0
                            0 9 8 0 0 0 0 6 0 
                            8 0 0 0 6 0 0 0 3
                            4 0 0 8 0 3 0 0 1
                            7 0 0 0 2 0 0 0 6  
                            0 6 0 0 0 0 2 8 0
                            0 0 0 4 1 9 0 0 5
                            0 0 0 0 8 0 0 7 9
*/
#include <stdio.h>

int is_solved = 0; // global

int check(int arr[9][9]){//0 if false
    int is_right = 1;
    int freq_arr[9] = {0};//0->1 1->2 ..... 8->9 {index->number}

    for(int i=0;i<9;i++){//row wise 
        for(int j=0;j<9;j++){
            if(arr[i][j]!=0){
                freq_arr[arr[i][j]-1] ++;
            }   
        }
        for(int k=0;k<9;k++){
            if(freq_arr[k]>1) return 0;
            freq_arr[k] = 0;
        }
    }
    for(int i=0;i<9;i++){
        if(freq_arr[i]>1) return 0;
        freq_arr[i] = 0;
    }

    for(int i=0;i<9;i++){//column wise 
        for(int j=0;j<9;j++){
            if(arr[j][i]!=0){
                freq_arr[arr[j][i]-1] ++;
            }
        }
        for(int k=0;k<9;k++){
            if(freq_arr[k]>1) return 0;
            freq_arr[k] = 0;
        }
    }
    for(int i=0;i<9;i++){
        if(freq_arr[i]>1) return 0;
        freq_arr[i] = 0;
    }

    for(int i=0;i<9;i+=3){
        for(int j=0;j<9;j+=3){

            for(int l=0;l<3;l++){
                for(int k=0;k<3;k++){
                    if(arr[i+l][j+k]) freq_arr[arr[i+l][j+k]-1] ++;
                }
            }
            
            for(int m=0;m<9;m++){
                if(freq_arr[m]>1) return 0;
                freq_arr[m] = 0;
            }

        }
    }

    return 1;
}

void solve(int arr[9][9],int i,int j){

    if(is_solved) return;

    if(i==9){
        printf("\n\n\n");
        for(int i=0;i<9;i++){
            for(int j=0;j<9;j++){
                printf("%d ",arr[i][j]);
            }
            printf("\n");
        }      
        is_solved = 1;
        printf("Your sudoku has been solved !\n");
        return;
    }

    if(arr[i][j] != 0){
        if(j<8) solve(arr,i,j+1);
        else solve(arr,i+1,0);
        return;
    }
    for(int k=1;k<=9;k++){
        arr[i][j] = k;
        if(check(arr)!=1){//invalid move
            arr[i][j] = 0;
        }
        else{//valid move
            if(j<8) solve(arr,i,j+1);
            else solve(arr,i+1,0);
            arr[i][j] = 0;
        }
    }
}

int main(){
    char ch;
    int arr[9][9],n=9;
    int row = 0,col = 0;
    FILE *fptr = fopen("board.txt","r");

    while ((ch = fgetc(fptr)) != EOF && row < 9) {
        if(ch >= '0' && ch <= '9') {
            arr[row][col] = ch - '0';
            col++;
            if(col == 9) {
                col = 0;
                row++;
            }
        }
    }


    fclose(fptr);

    if(check(arr)==0){
        printf("INVALID SUDOKU");
        return 0;
    }
    // printf("\n\n");
    // for(int i=0;i<n;i++){
    //     for(int j=0;j<n;j++){
    //         if(arr[i][j]==0) printf("_ ");
    //         else printf("%d ",arr[i][j]);
    //     }
    //     printf("\n");
    // }
    solve(arr,0,0);

    return 0;
}