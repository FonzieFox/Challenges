#include "Grid.h"

Cell::Cell(const char type) {
    this->type = type;
    switch (type) {
        case OBSTRUCTION:
        case DAMAGED: cost = 0; break;
        case VERTICAL: cost = 2; break;
        case HORIZONTAL: cost = 3; break;
        case CORNER_TL: cost = 5; break;
        case CORNER_TR: cost = 7; break;
        case CORNER_BL: cost = 11; break;
        case CORNER_BR: cost = 13; break;
        default: cost = -1; break;
    }
}

void Grid::process() {
    Cell* possibleCell;
    width = cells[0].size();
    height = cells.size();

    if (cells[0][0]->getType() == DAMAGED) cells[0][0] = cellRefs[CORNER_TL];
    if (cells[0][width-1]->getType() == DAMAGED) cells[0][width-1] = cellRefs[CORNER_TR];
    if (cells[height-1][width-1]->getType() == DAMAGED) cells[height-1][width-1] = cellRefs[CORNER_BR];
    if (cells[height-1][0]->getType() == DAMAGED) cells[height-1][0] = cellRefs[CORNER_BL];

    bool anyChange = true;
    while (anyChange) {
        anyChange = false;

        for (int row = 1; row < height - 1; ++row  ){
            if (isCellDamaged(0, row)) {
                possibleCell = getPossibleCell(0, row);
                if (possibleCell) {
                    cells[row][0] = possibleCell;
                    anyChange = true;
                }
            }
            if (isCellDamaged(width-1, row)) {
                possibleCell = getPossibleCell(width-1, row);
                if (possibleCell) {
                    cells[row][width - 1] = possibleCell;
                    anyChange = true;
                }
            }
        }

        for (int column = 1; column < width - 1; ++column  ) {
            if (isCellDamaged(column, 0)) {
                possibleCell = getPossibleCell(column, 0);
                if (possibleCell) {
                    cells[0][column] = possibleCell;
                    anyChange = true;
                }
            }
            if (isCellDamaged(column, height - 1)) {
                possibleCell = getPossibleCell(column, height - 1);
                if (possibleCell) {
                    cells[height - 1][column] = possibleCell;
                    anyChange = true;
                }
            }
        }


        for (int row = 1; row < height-1; row++) {
            for (int column = 1; column < width-1; column++) {
                if (!isCellDamaged(column, row)) continue;
                possibleCell = getPossibleCell(column, row);
                if (possibleCell) {
                    cells[row][column] = possibleCell;
                    anyChange = true;
                }
            }
        }
    }

    for (int row = 0; row < height; row++) {
        for (int column = 0; column < width; column++) {
            cost += cells[row][column]->getCost() * (1 + row + (column * 1000));
        }
    }

}

Cell* Grid::getPossibleCell(const int x, const int y) const {

    const sideState up = getSideState("U", x, y-1);
    const sideState down = getSideState("D", x, y+1);
    const sideState left = getSideState("L", x-1, y);
    const sideState right = getSideState("R", x+1, y);

    const int countUnknown = (up == UNKNOWN) + (down == UNKNOWN) + (left == UNKNOWN) + (right == UNKNOWN);
    const int countBlocked = (up == BLOCKED) + (down == BLOCKED) + (left == BLOCKED) + (right == BLOCKED);
    const int countConnected = 4 - countUnknown - countBlocked;

    if (countUnknown > 2) return nullptr;

    if (countBlocked == 2) {
        if (up == BLOCKED) {
            if (down == BLOCKED) return cellRefs.at(HORIZONTAL);
            if (right == BLOCKED) return cellRefs.at(CORNER_TR);
            if (left == BLOCKED) return cellRefs.at(CORNER_TL);
        }
        if (down == BLOCKED) {
            if (right == BLOCKED) return cellRefs.at(CORNER_BR);
            if (left == BLOCKED) return cellRefs.at(CORNER_BL);
        }
        if (left == BLOCKED) return cellRefs.at(VERTICAL);
    }
    if (countConnected == 2) {
        if (up == CONNECTED) {
            if (down == CONNECTED) return cellRefs.at(VERTICAL);
            if (left == CONNECTED) return cellRefs.at(CORNER_BR);
            if (right == CONNECTED) return cellRefs.at(CORNER_BL);
        }
        if (down == CONNECTED) {
            if (right == CONNECTED) return cellRefs.at(CORNER_TL);
            if (left == CONNECTED) return cellRefs.at(CORNER_TR);
        }
        if (right == CONNECTED) return cellRefs.at(HORIZONTAL);
    }

    return nullptr;
}

bool Grid::isSideBlocked(const string& side, const int x, const int y) const {
    if (x < 0) return true;
    if (x >= width) return true;
    if (y < 0) return true;
    if (y >= height) return true;
    return contains(&allowedFromSide.at(side + "X"), cells[y][x]->getTypeRef());
};
bool Grid::isSideConnected(const string& side, const int x, const int y) const {
    if (x < 0) return false;
    if (x >= width) return false;
    if (y < 0) return false;
    if (y >= height) return false;
    return contains(&allowedFromSide.at(side), cells[y][x]->getTypeRef());
};
bool Grid::isCellDamaged(const int x, const int y) const {
    if (x < 0) return false;
    if (x >= width) return false;
    if (y < 0) return false;
    if (y >= height) return false;
    return cells[y][x]->getType() == DAMAGED;
}

sideState Grid::getSideState(const string& side, int x, int y) const {
    if (isSideBlocked(side, x, y)) return BLOCKED;
    if (isSideConnected(side, x, y)) return CONNECTED;
    return UNKNOWN;
}