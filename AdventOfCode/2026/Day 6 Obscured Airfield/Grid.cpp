#include "Grid.h"

void Grid::fixConnections() {
    vector<int> cores;
    vector<int> connections;
    for (Cell& cell : cells) {
        cores.push_back(cell.value());
        for (const int num : cell.getUnordered())
            if (find(connections.begin(), connections.end(), num) == connections.end())
                connections.push_back(num);
    }
    for (const int connection : connections)
        if (find(cores.begin(), cores.end(), connection) == cores.end())
            cells.push_back(Cell({connection}));

    bool anyChange = true;
    while (anyChange) {
        anyChange = false;
        for (Cell& cell : cells)
            for (Cell& search : cells) {
                if (&cell == &search) continue;
                vector<int> searchValues = search.getUnordered();
                if (find(searchValues.begin(), searchValues.end(), cell.value()) != searchValues.end()) {
                    vector<int> cellValues = cell.getUnordered();
                    if (find(cellValues.begin(), cellValues.end(), search.value()) == cellValues.end()) {
                        cell.pushValue(search.value());
                        anyChange = true;
                    }
                }
            }
    }

}

void Grid::createGrid() {

    const int wallSize = sqrt(cells.size());
    grid.resize(wallSize);
    for (int i = 0; i < wallSize; i++)
        grid[i].resize(wallSize);


    // SETTING CORNERS
    vector<Cell*> cornerCells;
    for (Cell& cell : cells) {
        if (!cell.isUsed() && cell.getUnordered().size() == 3) {
            cornerCells.push_back(&cell);
            cell.use();
        }
        if (cornerCells.size() == 4) break;
    }
    for (Cell* cell : cornerCells) cell->unuse();
    cornerCells[0]->setValue(RIGHT, cornerCells[0]->getUnordered()[1]);
    cornerCells[0]->setValue(DOWN, cornerCells[0]->getUnordered()[2]);
    cornerCells[0]->use();
    grid[0][0] = cornerCells[0];

    // TOP/LEFT SETTING WALLS
    int colIndex = 1 , rowIndex = 1;
    while (rowIndex < wallSize || colIndex < wallSize) {
        for (Cell& cell : cells) {
            if (cell.getUnordered().size() > 4 || cell.isUsed()) continue;
            if (colIndex < wallSize && areConnected(&cell, grid[colIndex-1][0])) {
                grid[colIndex][0] = &cell;
                cell.use();
                colIndex++;
            } else if (rowIndex < wallSize && areConnected(&cell, grid[0][rowIndex-1])) {
                grid[0][rowIndex] = &cell;
                cell.use();
                rowIndex++;
            }
        }
    }

    // FILLING THE BOARD
    colIndex = 1 , rowIndex = 1;
    while (rowIndex < wallSize) {
        for (Cell& cell : cells) {
            if (cell.isUsed()) continue;
            if (colIndex < wallSize && areConnected(&cell, grid[colIndex-1][rowIndex]) && areConnected(&cell, grid[colIndex][rowIndex-1])) {
                grid[colIndex][rowIndex] = &cell;
                cell.use();
                colIndex++;
            }
            if (colIndex == wallSize) {
                rowIndex++;
                colIndex = 1;
            }
        }
    }
}

bool Grid::areConnected(const Cell* cell1, const Cell* cell2) {
    if (cell1 == cell2) return false;
    vector<int> searchValues = cell2->getUnordered();
    if (find(searchValues.begin(), searchValues.end(), cell1->value()) != searchValues.end()) {
        vector<int> cellValues = cell1->getUnordered();
        if (find(cellValues.begin(), cellValues.end(), cell2->value()) != cellValues.end())
            return true;
    }
    return false;
}

vector<int> Grid::findID(const int id) const {
    const int wallSize = sqrt(cells.size());
    for (int i = 0; i < wallSize; i++) {
        for (int j = 0; j < wallSize; j++) {
            if (grid[i][j]->value() == id) return {i+20, j+26};
        }
    }
    return {-1};
}

void Grid::rotate() {
    const int wallSize = sqrt(cells.size());
    vector<vector<Cell*>> newCells;
    newCells.resize(wallSize);
    for (int i = 0; i < wallSize; i++) newCells[i].resize(wallSize);

    for (int i = 0; i < wallSize; i++) {
        for (int j = 0; j < wallSize; j++) {
            newCells[i][j] = grid[wallSize-1-j][i];
        }
    }
    grid = newCells;
}