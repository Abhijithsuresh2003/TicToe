#ifndef HEADER_H
#define HEADER_H

typedef struct player
{
	char player_name1[20];
	char player_name2[20];
	int arr[3][3];
	//int count;
}PLAYER;
void loading(int*);
int yes_no(int*);
void How_To_play(PLAYER *);
int process(int  row, PLAYER *NAME);
void print(int  row, PLAYER *NAME);
void print_winner(int row, PLAYER *NAME);
int check(PLAYER * NAME);
//char arr[3][3] = {0};
#endif
