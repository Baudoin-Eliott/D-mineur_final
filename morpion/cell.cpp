#include "cell.h"

void Initialization(Cell* cell, bool isMined, bool isreaveled, bool isFlaged, int asj_mine) {
	//initialisation banal
	cell->isMine = isMined;
	cell->isReavel = isreaveled;
	cell->isFlag = isFlaged;
	cell->adj_mine = asj_mine;
}