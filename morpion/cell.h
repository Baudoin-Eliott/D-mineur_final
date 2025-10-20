#pragma once
//definition de la structure cell
struct Cell {
	bool isMine;
	bool isReavel;
	bool isFlag;
	int adj_mine;
};

void Initialization(Cell* cell, bool isMined, bool isreaveled, bool isFlaged, int adj_mine);