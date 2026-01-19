#include<stdio.h>
#include<stdlib.h>
#include"header.h"
int main()
{
	PLAYER NAME = {0};
	int row = 1, col = 40;
	system("clear");
	printf("%100s\n", "---------------------------------------------");
	printf("%100s\n","--------------TIC-TOE------------------------");
	printf("%100s\n","---------------------------------------------");
	loading(&row);
	printf("%91s", "Are you sure want to continue(Y/N): ");
	if(!yes_no(&row))
	{
		return 0;
	}
	How_To_play(&NAME);
	loading(&row);
	print(row, &NAME);
}
