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
        for (Cell& cell : cells) {
            for (Cell& search : cells) {
                if (&cell == &search) continue;
                for (int num : search.getUnordered()) {
                    if (cell.value() == num)
                        vector<int> cellValues = cell.getUnordered();
                        if (find(cellValues.begin(), cellValues.end(), num) == cell.getUnordered().end()) {
                            cell.pushValue(num);
                            anyChange = true;
                    }
                }
            }
        }
    }

}

void Grid::createGrid() {

    const int wallSize = sqrt(cells.size());
    grid.resize(wallSize);
    for (vector<Cell*> row : grid) row.resize(wallSize);

    // SETTING CORNERS
    vector<Cell*> cornerCells;
    bool anyChange = true;
    for (int corner = 1; corner <=4; corner++) {
        for (Cell& cell : cells) {
            if (!cell.isUsed() && cell.getUnordered().size() == 3) {
                cornerCells.push_back(&cell);
                cell.use();
            }
        }
    }
    for (Cell* cell : cornerCells) cell->unuse();
    cornerCells[0]->setValue(RIGHT, cornerCells[0]->getUnordered()[1]);
    cornerCells[0]->setValue(DOWN, cornerCells[0]->getUnordered()[2]);
    cornerCells[0]->use();
    grid[0][0] = cornerCells[0];

    // TOP/LEFT SETTING WALLS
    Cell* chainWallPiece[2] = {cornerCells[0], cornerCells[0]};
    char done = 0;
    while (done < 3) {
        done = false;
        for (Cell& cell : cells) {
            if (cell.getUnordered().size() != 4 || cell.isUsed()) continue;
            for (const int num : cell.getUnordered()) {
                if (done != 1 && num == chainWallPiece[0]->getValue(RIGHT)) {
                    cell.setValue(LEFT, num);
                    cell.use();
                    chainWallPiece[0] = &cell;
                    if (find(cornerCells.begin(), cornerCells.end(), chainWallPiece[0]) == cornerCells.end()) {
                        chainWallPiece[0]->use();
                        grid[0][wallSize] = chainWallPiece[0];
                        done++;
                        break;
                    }
                } else if (done != 2 && num == chainWallPiece[1]->getValue(DOWN)) {
                    cell.setValue(UP, num);
                    cell.use();
                    chainWallPiece[1] = &cell;
                    if (find(cornerCells.begin(), cornerCells.end(), chainWallPiece[1]) == cornerCells.end()) {
                        chainWallPiece[1]->use();
                        grid[wallSize][0] = chainWallPiece[1];
                        done=+2;
                    }
                }
            }
            if (done == 3) break;
        }
    }

    // FILLING THE BOARD
    while (*chainWallPiece != grid[wallSize][wallSize]) {
        for (int i = 1; i < wallSize; i++) {
            for (int j = 1; j < wallSize; j++) {
                chainWallPiece[0] = grid[i-1][j];
                chainWallPiece[1] = grid[i][j-1];

                for (Cell& cell : cells) {
                    if (cell.getUnordered().size() != 4 || cell.isUsed()) continue;
                    for (const int num : cell.getUnordered()) {
                        if (done != 1 && num == chainWallPiece[0]->getValue(RIGHT)) {
                            cell.setValue(LEFT, num);
                            cell.use();
                            chainWallPiece[0] = &cell;
                            done++;
                        } else if (done != 2 && num == chainWallPiece[1]->getValue(DOWN)) {
                            cell.setValue(UP, num);
                            cell.use();
                            chainWallPiece[1] = &cell;
                            done=+2;
                        }
                    }
                    if (done == 3) break;
                }

            }
        }


    }

}
