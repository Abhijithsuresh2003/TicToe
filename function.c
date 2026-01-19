#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include"header.h"
void loading(int *row)
{
	 for(int i = 0; i < 10; i++)
        {
		//printf("\033[%d;%dH", *row, 40);
                printf("%62s", "Loading");
                for(int j = 1; j <= 10; j++)
                {
                        if(j <= i)
                                printf(".");
                        else
                                printf(" ");
                }
                printf("\r");
                fflush(stdout);
                usleep(200000);
        }
	(*row)++;
	printf("\n");
}
int yes_no(int *row)
{
	char ch;
	scanf("%c", &ch);
	if((ch == 'y' || ch == 'Y'))
	{
		return 1;
	}
	else
	{
		return 0;
	}
	(*row)++;
}
void How_To_play(PLAYER *NAME)
{
    int num = 1;
    int row = 5;   // starting row
    int col = 65;  // starting column

    printf("\033[2J");   // clear screen
    printf("\033[36m");  // cyan color

    // Top border
    printf("\033[%d;%dH+-----+-----+-----+", row++, col);

    for (int i = 0; i < 3; i++) 
    {
        // Empty row for spacing
        printf("\033[%d;%dH|     |     |     |", row++, col);

        // Number row
        printf("\033[%d;%dH|", row, col);
        for (int j = 0; j < 3; j++) {
            printf("  %d  |", num++);
        }
        row++;

        // Empty row for spacing
        printf("\033[%d;%dH|     |     |     |", row++, col);

        // Separator or bottom border
       // if (i < 2)
          //  printf("\033[%d;%dH+-----+-----+-----+", row++, col);
        //else
            printf("\033[%d;%dH+-----+-----+-----+", row++, col);
    }

    printf("\033[0m\n");  // reset color
   // printf("\033[4;31m\033[%d;%dHHOW TO PLAY\033[0m", row++, col);
    char name[20];
    for(int i = 1; i <= 2; i++)
    {
	    printf("\033[%d;%dHEnter the player%d name : ",row++,col, i);
	    scanf("\n%[^\n]", name);
	    if(i== 1)
		    strcpy(NAME -> player_name1, name);
	    else
		    strcpy(NAME -> player_name2, name);

    }
    
}
void print(int row, PLAYER *NAME)
{
    int s_row = row + 1;
    system("clear");
    printf("\033[%d;%dH%s\033[31m[X]\033[0m, %s\033[34m[O]\033[0m", row++, 65, NAME -> player_name1, NAME -> player_name2);
    int option;
    int col = 65;  // starting column
    //row++;
    for(int k = 1; k <= 9; k++)
    {
	    if(k % 2)
	    {
label1:
		    printf("\033[%d;%dHEnter the position - %s\033[31m[X]: ",row, 65, NAME -> player_name1);
		    printf("\033[%d;%dH", row, 100);
		    scanf("%d", &option);
		    printf("\033[0m");
		    if(NAME-> arr[(option - 1) / 3][(option - 1) % 3] ==  0)
		    {
			    NAME-> arr[(option - 1) / 3][(option - 1) % 3] = 1;
			    row++;
		    }
		    else
		    {
			    printf("Wrong entry");
			    goto label1;
		    } 
	    }
	    else
	    {
label2:
		    printf("\033[%d;%dHEnter the position - %s\033[34m[O]:", row, 65, NAME -> player_name2);
		    printf("\033[%d;%dH", row, 100);
		    scanf("%d", &option);
		    printf("\033[0m");
		    if(NAME-> arr[(option - 1) / 3][(option - 1) % 3] == 0)
		    {
			    NAME-> arr[(option - 1) / 3][(option - 1) % 3] = 2;
			    row++;
		    }
		    else
		    {
			    goto label2;
		    } 
	    }
		    printf("\033[%d;%dH+-----+-----+-----+", row++, 65);
	    for (int i = 0; i < 3; i++) 
	    {
		    // Empty row for spacing
		    printf("\033[%d;%dH|     |     |     |", row++, 65);

		    // Number row
		    printf("\033[%d;%dH|", row, col);
		    for (int j = 0; j < 3; j++) {
			    if(NAME -> arr[i][j] == 1)
			    {
				    printf("  \033[31mX  \033[0m|");
			    }
			    else if(NAME -> arr[i][j] == 2)
			    {
				    printf("  \033[34mO  \033[0m|");

			    }
			    else
			    {

				    printf("     |\033[0m");
			    }
		    }
		    row++;

		    // Empty row for spacing
		    printf("\033[%d;%dH|     |     |     |", row++, 65);

		    // Separator or bottom border
		    if (i < 2)
			    printf("\033[%d;%dH+-----+-----+-----+\033", row++, 65);
		    else
			    printf("\033[%d;%dH+-----+-----+-----+\033", row++, 65);
	    }
	    if(k >= 5)
	    {
		    print_winner(row, NAME);
	    }
		    row = s_row;
    }

}
int check(PLAYER * NAME)
{
	for(int i = 0; i < 3;i++)
	{
		if(NAME -> arr[i][0] == NAME -> arr[i][1] && NAME -> arr[i][1] == NAME -> arr[i][2])
		{
			return NAME -> arr[i][0];
		}
		else if(NAME -> arr[0][i] == NAME -> arr[1][i] && NAME -> arr[1][i] == NAME -> arr[2][i])
		{
			return NAME -> arr[0][i];
		}
	}
		if(NAME -> arr[0][0] == NAME -> arr[1][1] && NAME -> arr[1][1] ==  NAME -> arr[2][2])
		{
			return NAME -> arr[0][0];
		}
		if(NAME -> arr[0][2] == NAME -> arr[1][1] && NAME -> arr[1][1] == NAME -> arr[2][0])
		{
			return NAME -> arr[0][2];
		}
		return 0;
}
void print_winner(int row, PLAYER *NAME)
{
	int i = 0;
	system("clear");
	if(check(NAME) == 1)
	{
		while( i < 10)
		{
			printf("\033[%d;%dHWINNER IS %s\033[31m[X]⭐\033[0m\n", row, 65, NAME -> player_name1);
			fflush(stdout);
			sleep(1);
			printf("\033[%d;%dHWINNER IS %s\033[31m[X]🌟\033[0m\n", row, 65, NAME -> player_name1);
			fflush(stdout);
			sleep(1);
			printf("\033[%d;%dHWINNER IS %s\033[31m[X]✨\033[0m\n", row, 65, NAME -> player_name1);
			fflush(stdout);
			sleep(1);
			i++;
		}
		exit(0);
	}
	else if(check(NAME) == 2)
	{
		while( i < 10)

		{
			printf("\033[%d;%dHWINNER IS %s\033[34m[O]⭐\033[0m\n", row, 65, NAME -> player_name2);
			fflush(stdout);
			sleep(1);
			printf("\033[%d;%dHWINNER IS %s\033[34m[O]🌟\033[0m\n", row, 65, NAME -> player_name2);
			fflush(stdout);
			sleep(1);
			printf("\033[%d;%dHWINNER IS %s\033[34m[O]✨\033[0m\n", row, 65, NAME -> player_name2);
			fflush(stdout);
			sleep(1);
			i++;
		}
		exit(0);
	}
	return;
}

