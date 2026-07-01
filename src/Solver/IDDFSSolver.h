#include<bits/stdc++.h>
#include "../Model/RubiksCube.h"
#include "DFSSolver.h"

#ifndef RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H

template<typename T, typename H>
class IDDFSSolver {
private:
    int max_search_depth;

public:
    T rubiksCube;
    IDDFSSolver(T _rubiksCube, int _max_search_depth = 8) {
        rubiksCube = _rubiksCube;
        max_search_depth = _max_search_depth;
    }

    std::vector<RubiksCube::MOVE> solve() {
        std::vector<RubiksCube::MOVE> moves;
        if (rubiksCube.isSolved()) {
            return moves; 
        }

        for (int i = 1; i <= max_search_depth; i++) {
            DFSSolver<T, H> dfsSolver(rubiksCube, i);
            moves = dfsSolver.solve();
            
            if (dfsSolver.rubiksCube.isSolved()) {
                rubiksCube = dfsSolver.rubiksCube;
                return moves; 
            }
        }

        return std::vector<RubiksCube::MOVE>(); 
    }
};

#endif //RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H