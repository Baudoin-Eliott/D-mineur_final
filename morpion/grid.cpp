#include<iostream>
#include "grid.h"

void Initialization(Grid* grid, int nb_row, int nb_collumn) {
	//initialisation clasique
	grid->row = nb_row;
	grid->column = nb_collumn;
	grid->map = (Cell*)malloc(sizeof(Cell) * nb_collumn * nb_row);
	for (int i = 0; i < grid->row; i++) {
		for (int j = 0; j < grid->column; j++) {
			Cell* cell = GetCell(grid, i, j);
			Initialization(cell, false, false, false, 0);
		}
	}
}

Cell* GetCell(Grid* grid, int row, int col)
{
	//on verifie les index et return la cellule
	if (row < 0 || row >= grid->row)
		return nullptr;

	if (col < 0 || col >= grid->column)
		return nullptr;

	return &grid->map[row * grid->column + col];
}

void GenerateBomb(Grid* grid, int forbidenX, int forbidenY) {
	//calcule du nimbre de bombe a placer
	int nb_bomb = grid->row * grid->column * 0.15f;
	//randomisation
	srand(time(NULL));
	for (int i = 0; i < nb_bomb; i++) {
		int pos;
		//on prend une pos qui n'es pas les 8 case autour de la notre pour etre sur d'ouvrire une "breche" lors du premier coup
		do { pos = rand() % (grid->row * grid->column); } while (
			pos == CalculatePos(grid, forbidenX, forbidenY)
			|| pos == CalculatePos(grid, forbidenX - 1, forbidenY - 1)
			|| pos == CalculatePos(grid, forbidenX - 1, forbidenY)
			|| pos == CalculatePos(grid, forbidenX - 1, forbidenY + 1)
			|| pos == CalculatePos(grid, forbidenX, forbidenY - 1)
			|| pos == CalculatePos(grid, forbidenX, forbidenY + 1)
			|| pos == CalculatePos(grid, forbidenX + 1, forbidenY - 1)
			|| pos == CalculatePos(grid, forbidenX + 1, forbidenY)
			|| pos == CalculatePos(grid, forbidenX + 1, forbidenY + 1)
			);
		//on met une mine
		grid->map[pos].isMine = true;
	}
}

int CalculatePos(Grid* grid, int x, int y) {
	return x * grid->column + y;
}

void CalculateCellValue(Grid* grid) {
	//on parcours les cellule, si c'est des mines, on incrementer les valeur des cellules adjacante
	for (int i = 0; i < grid->row; i++) {
		for (int j = 0; j < grid->column; j++) {

			if (grid->map[i * grid->column + j].isMine) {
				Cell* cell = GetCell(grid, i - 1, j - 1);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i - 1, j + 1);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i - 1, j);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i, j - 1);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i, j + 1);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i + 1, j - 1);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i + 1, j + 1);
				if (cell != nullptr) cell->adj_mine += 1;

				cell = GetCell(grid, i + 1, j);
				if (cell != nullptr) cell->adj_mine += 1;
			}

		}
	}
}

void ShowBomb(Grid* grid)
{
	//on pacours les cellules, et les revele si c'est des bombe
	for (int i = 0; i < grid->row; i++) {
		for (int j = 0; j < grid->column; j++) {
			Cell* cell = GetCell(grid, i, j);
			if (cell->isMine) cell->isReavel = true;
		}
	}
}

void FreeGrid(Grid* grid) {
	//on libere la memoire
	free(grid->map);
}