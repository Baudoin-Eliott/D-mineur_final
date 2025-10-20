#pragma once
#include "cell.h"
//definition de la structure grid
struct Grid {
	Cell* map;
	int row;
	int column;
	int nb_mine;
};

void Initialization(Grid* grid, int nb_row, int nb_collumn);

void GenerateBomb(Grid* grid, int forbidenX, int forbidenY);

int CalculatePos(Grid* grid, int x, int y);

Cell* GetCell(Grid* grid, int row, int col);

void CalculateCellValue(Grid* grid);

void ShowBomb(Grid* grid);

void FreeGrid(Grid* grid);