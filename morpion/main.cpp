#include<iostream>
#include <conio.h>
#include "grid.h"
#include "cell.h"


int AskInt(int min, int max, const char* msg = "", bool isBorned = true) {
	//on demande une valeur
	int value;
	do {
		if (msg == "") {
			//message perso si jamais
			if (isBorned) std::cout << "Entrez une valeur entre " << min << " et " << max << "." << std::endl;
			else std::cout << "Veuillez entrer un nombre." << std::endl;
		}
		else std::cout << msg << std::endl;
		std::cin >> value;
		//en cas d'erreur d'input
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Merci d'entrer un nombre." << std::endl;
			continue;
		}
	} while (isBorned ? (value < min || value > max) : false);
	return value;
}

int CalculatePos(const Grid* grid, int x, int y) {
	return x * grid->column + y;
}

void Print_map(const Grid* grid, int x, int y) {
	//on clear la console
	system("cls");
	//on ecris en blanc
	std::cout << "\033[0m";
	//numerotage des collones
	std::cout << "  ";
	for (int i = 0; i < grid->column; i++) std::cout << (i < 10 ? "   " : "  ") << i;
	std::cout << "\n";

	for (int i = 0; i < grid->row; i++) {
		//on gere les ligne orizontale
		std::cout << "   ";
		for (int j = 0; j < grid->column; j++) {
			//ici c'est la couleur pour le viseur
			if ((i == x || i == x + 1) && (j == y || j == y + 1)) std::cout << "\033[31m";
			else std::cout << "\033[0m";
			std::cout << "+";
			if (j == y + 1) std::cout << "\033[0m";
			std::cout << "---";
		}

		std::cout << "+\n";
		std::cout << i << (i < 10 ? " " : "");
		for (int j = 0; j < grid->column; j++) {
			if (i == x && (j == y || j == y + 1)) std::cout << "\033[31m";
			else std::cout << "\033[0m";
			std::cout << " | ";
			if (j == y + 1) std::cout << "\033[0m";
			int pos = CalculatePos(grid, i, j);
			if (grid->map[pos].isReavel) {
				if (grid->map[pos].isMine) {
					std::cout << "\033[31m";
					std::cout << "*";
					std::cout << "\033[0m";
				}


				else std::cout << grid->map[pos].adj_mine;
			}
			else if (grid->map[pos].isFlag) std::cout << "F";
			else std::cout << " ";
		}
		std::cout << " |\n";


	}
	std::cout << "   ";
	for (int j = 0; j < grid->column; j++) {
		std::cout << "+---";


	}
	std::cout << "+\n";



}

void Mark(Grid* grid, int x, int y) {
	//on vien activer le flags de la cellule
	Cell* cell = GetCell(grid, x, y);
	cell->isFlag = !cell->isFlag;
}

void Reveal(Grid* grid, int x, int y) {
	//on recupere la cellule
	Cell* cell = GetCell(grid, x, y);
	//si jamais y'a un drapeau, on ignore
	if (cell->isFlag) return;
	//sinon on reveal
	cell->isReavel = true;
	//si jamais y'a pas de mine a coté on revele les cases adjacente (8)
	if (cell->adj_mine == 0) {
		
		//les cases du dessous
		if (x > 0) {
			//au millieu
			cell = GetCell(grid, x - 1, y);
			if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x - 1, y);
			//a gauhce
			if (y > 0) {
				cell = GetCell(grid, x - 1, y - 1);
				if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x - 1, y - 1);
			}
			//a droite
			if (y < grid->column - 1) {
				cell = GetCell(grid, x - 1, y + 1);
				if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x - 1, y + 1);
			}
		}
		//a gauche
		if (y > 0) {
			cell = GetCell(grid, x, y - 1);
			if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x, y - 1);
		}
		//a droite
		if (y < grid->column - 1) {
			cell = GetCell(grid, x, y + 1);
			if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x, y + 1);
		}
		//les cases du haut
		if (x < grid->row - 1) {
			//au millieux
			cell = GetCell(grid, x + 1, y);
			if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x + 1, y);
			//a gauche
			if (y > 0) {
				cell = GetCell(grid, x + 1, y - 1);
				if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x + 1, y - 1);
			}
			//a droite
			if (y < grid->column - 1) {
				cell = GetCell(grid, x + 1, y + 1);
				if (cell->isReavel == false && cell->isMine == false) Reveal(grid, x + 1, y + 1);
			}
		}

	}
}

void StartGame() {
	//on demande la difficulter entre 1 et 4
	int dif = AskInt(1, 4, "Veillez choisir une difficulter :\nFacile :9x9(tapper 1)\n Normal : 16x16(tapper 2)\n Difficile : 30x16(tapper 3)\n Personnaliser(tapper 4)");
	
	
	//initialisisation de la struct grid
	Grid grid;
	switch (dif) {
	case(1):
		Initialization(&grid, 9, 9);
		break;
	case(2):
		Initialization(&grid, 16, 16);
		break;
	case(3):
		Initialization(&grid, 16, 30);
		break;
	case(4):
		int row = AskInt(0, 0, "Veillez entre le nombre de lignes :", false);
		int collumn = AskInt(0, 0, "Veillez entre le nombre de collones :", false);
		Initialization(&grid, row, collumn);
		break;
	}

	//variable qui gere la boucle principal du jeu
	bool playing = 1;

	//premier coup du joueur (on ne genereras pas de bombe dans les cases adjacente)
	int x = AskInt(0, grid.row - 1);
	int y = AskInt(0, grid.column - 1);

	//97 = a = decouvrire la case
	char move = 97;

	//on genere les bombes, x et y sont les coordoner bannies
	GenerateBomb(&grid, x, y);

	//on vien calculer la valeur de chaque case (les bombes adjacentes)
	CalculateCellValue(&grid);


	while (playing == 1) {

		//ici les deux actions possible, flags et reveal
		if (move == 97) Reveal(&grid, x, y);
		else Mark(&grid, x, y);
		
		//si jamais on vien de reveal une bombe, on meurt
		if (GetCell(&grid, x, y)->isMine == true && move == 97) {
			std::cout << "Boom ! Mauvaise pioche !" << std::endl;
			playing = 0;
			continue;
		}

		//on affiche la map, x et y sont les coordonées du viseur
		Print_map(&grid, x, y);

		//on remet mouse a zero pour laisser l'utilisateur choisir
		move = 0;
		//tant que move != a ou e (reveal ou flag)
		while (move != 97 && move != 101) {
			move = _getch();
			switch (move) {
			//z
			case(122):
				//si on sort pas de la map
				if (x > 0) x -= 1;
				break;
			//s
			case(115):
				//idem
				if (x < grid.row - 1) x += 1;
				break;
			//d
			case(100):
				//idem
				if (y < grid.column - 1) y += 1;
				break;
			//q
			case(113):
				//idem
				if (y > 0) y -= 1;
				break;
			}
			//a chaque mouvement on re-affiche la map
			Print_map(&grid, x, y);
		}

	}
	//met en evidance la map
	ShowBomb(&grid);
	//on affiche la map avec les bombes
	Print_map(&grid, -2, -2);
	//on libere la memoire
	FreeGrid(&grid);
}

int main() {

	int replay = 1;
	while (replay == 1) {
		StartGame();
		replay = AskInt(0, 1, "voulez vous rejouer ? (0 = no, 1 = yes)");
	}
	std::cout << "Merci d'avoir jouer au Demineur par Eliott Baudoin !" << std::endl;

	return 0;
}