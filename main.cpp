

#include <bits/stdc++.h>
#include <chrono>

// Explicitly include the Bitboard model since we aren't using the Pattern Databases here!
#include "Model/RubiksCubeBitboard.cpp" 

// Include the Blind Solvers
#include "Solver/BFSSolver.h"
#include "Solver/DFSSolver.h"
#include "Solver/IDDFSSolver.h"

using namespace std;

int main() {
    int choice;
    cout << "=========================================\n";
    cout << " Rubik's Cube Blind Search Benchmarking \n";
    cout << "=========================================\n";
    cout << "1. Run BFS (Breadth-First Search)\n";
    cout << "2. Run DFS (Depth-First Search)\n";
    cout << "3. Run IDDFS (Iterative Deepening DFS)\n";
    cout << "Enter your choice (1, 2, or 3): ";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid choice. Exiting.\n";
        return 1;
    }

    RubiksCubeBitboard cube;
    
    // 1. Scramble EXACTLY 8 times
    cout << "\n--- Initial Scrambled State (8 Moves) ---\n";
    auto shuffleMoves = cube.randomShuffleCube(8);
    cube.print();
    
    cout << "Scramble Sequence Generated (" << shuffleMoves.size() << " moves): ";
    for (auto move: shuffleMoves) cout << cube.getMove(move) << " ";
    cout << "\n\n";

    // Variables for benchmarking
    vector<RubiksCube::MOVE> moves;
    chrono::time_point<chrono::high_resolution_clock> start_time, end_time;

    // 2. Start the Selected Algorithm
    if (choice == 1) {
        cout << "Solving with BFS (Breadth-First Search)...\n";
        start_time = chrono::high_resolution_clock::now();
        
        BFSSolver<RubiksCubeBitboard, HashBitboard> bfsSolver(cube);
        moves = bfsSolver.solve();
        
        end_time = chrono::high_resolution_clock::now();
    } 
    else if (choice == 2) {
        cout << "Solving with DFS (Depth-First Search)...\n";
        start_time = chrono::high_resolution_clock::now();
        
        // DFS usually requires a max depth so it doesn't search infinitely. 
        // We set it to 9 since we know the scramble is at most 8 moves.
        DFSSolver<RubiksCubeBitboard, HashBitboard> dfsSolver(cube, 9);
        moves = dfsSolver.solve();
        
        end_time = chrono::high_resolution_clock::now();
    } 
    else if (choice == 3) {
        cout << "Solving with IDDFS (Iterative Deepening DFS)...\n";
        start_time = chrono::high_resolution_clock::now();
        
        // IDDFS also takes a max depth parameter
        IDDFSSolver<RubiksCubeBitboard, HashBitboard> iddfsSolver(cube, 9);
        moves = iddfsSolver.solve();
        
        end_time = chrono::high_resolution_clock::now();
    }

    // 3. Apply solution to verify
    for(int i = 0; i < moves.size(); i++) {
        cube.move(moves[i]);
    }

    // 4. Print results
    cout << "\n--- Final State ---\n";
    cube.print();
    
    cout << "Solution Sequence (" << moves.size() << " moves): ";
    for (auto move: moves) cout << cube.getMove(move) << " ";
    cout << "\n\n";

    if (cube.isSolved()) {
        cout << "Status: SOLVED SUCCESSFULLY!\n";
    } else {
        cout << "Status: FAILED TO SOLVE.\n";
    }

    // Print Exact Time
    auto duration_ms = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
    double duration_seconds = duration_ms / 1000.0;
    cout << "Time Taken: " << duration_ms << " ms (" << duration_seconds << " seconds)\n";
    cout << "=========================================\n";

    return 0;
}
