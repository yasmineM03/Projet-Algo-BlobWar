#include "strategy.h"
#include <omp.h>


void Strategy::applyMove(const movement& mv, Uint16 player) {
    _blobs.set(mv.nx, mv.ny, player);

    if (abs(mv.nx - mv.ox) > 1 || abs(mv.ny - mv.oy) > 1) {
        _blobs.set(mv.ox, mv.oy, -1);
    }

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int x = mv.nx + dx;
            int y = mv.ny + dy;
            if (x >= 0 && x < 8 && y >= 0 && y < 8) {
                if (_blobs.get(x, y) == 1 - player) {
                    _blobs.set(x, y, player);
                }
            }
        }
    }
}




int Strategy::estimateScoreBoard(Uint16 player) {
    int score = 0;

    for (int x = 0; x < 8; x++) {
        for (int y = 0; y < 8; y++) {
            int cell = _blobs.get(x, y);

            if (cell == player) {
                score += 2;
                bool hasFreeNeighbor = false;

                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue;

                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
                            if (_blobs.get(nx, ny) == -1 && !_holes.get(nx, ny)) {
                                hasFreeNeighbor = true;
                            }
                        }
                    }
                }

                if (!hasFreeNeighbor) {
                    score += 1; // Blob bloqué = bonus
                }
            }

            else if (cell == 1 - player) {
                score -= 2;
                bool hasFreeNeighbor = false;

                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue;

                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
                            if (_blobs.get(nx, ny) == -1 && !_holes.get(nx, ny)) {
                                hasFreeNeighbor = true;
                            }
                        }
                    }
                }

                if (!hasFreeNeighbor) {
                    score -= 1; // Blob bloqué = bonus
                }
            }
        }
    }

    return score;
}


Sint32 Strategy::estimateCurrentScore (movement mv,Uint16 player) const {
    int score = 0;
    if (abs(mv.nx - mv.ox) <= 1 && abs(mv.ny - mv.oy) <= 1) {
        score += 1;
    }
    for (int cx = -1; cx < 2; cx++) {
        for (int cy = -1; cy < 2; cy++) {
            int voisinx = mv.nx + cx;
            int voisiny = mv.ny + cy;
            if (voisinx >= 0 && voisinx < 8 && voisiny >= 0 && voisiny < 8) {
                if (_blobs.get(voisinx, voisiny) == 1 - player) {
                    score += 1;
                }
            }
        }
    }
    return score;
}

vector<movement>& Strategy::computeValidMoves (vector<movement>& valid_moves,Uint16 player) const {
        movement mv(0, 0, 0, 0);
        valid_moves.clear();

        for (mv.ox = 0; mv.ox < 8; mv.ox++) {
            for (mv.oy = 0; mv.oy < 8; mv.oy++) {

                if (_blobs.get(mv.ox, mv.oy) == player) {
                    for (mv.nx = std::max(0, mv.ox - 2); mv.nx <= std::min(7, mv.ox + 2); mv.nx++) {
                        for (mv.ny = std::max(0, mv.oy - 2); mv.ny <= std::min(7, mv.oy + 2); mv.ny++) {
                            if (_holes.get(mv.nx, mv.ny)) continue;
                            if (_blobs.get(mv.nx, mv.ny) != -1) continue;
    
                            valid_moves.push_back(mv);
                        }
                    }
                }
            }
        }
    
        return valid_moves;
    }

void Strategy::defaultMove () {
    movement mv(0,0,0,0);
    for(mv.ox = 0 ; mv.ox < 8 ; mv.ox++) {
        for(mv.oy = 0 ; mv.oy < 8 ; mv.oy++) {
            if (_blobs.get(mv.ox, mv.oy) == (int) _current_player) {
                for(mv.nx = std::max(0,mv.ox-2) ; mv.nx <= std::min(7,mv.ox+2) ; mv.nx++) {
                    for(mv.ny = std::max(0,mv.oy-2) ; mv.ny <= std::min(7,mv.oy+2) ; mv.ny++) {
                        if (_holes.get(mv.nx, mv.ny)) continue;
                        if (_blobs.get(mv.nx, mv.ny) == -1) goto end_choice;
                    }
                }
            }
        }
    }

end_choice:
     _saveBestMove(mv);
     return;
}

void Strategy::gloutonMove(Uint16 player) {
    movement bestmv(0, 0, 0, 0);
    movement mv(0, 0, 0, 0);
    int scoreMax = -9999;
    for (mv.ox = 0; mv.ox < 8; mv.ox++) {
        for (mv.oy = 0; mv.oy < 8; mv.oy++) {
            if (_blobs.get(mv.ox, mv.oy) == (int)player) {
                for (mv.nx = std::max(0, mv.ox - 2); mv.nx <= std::min(7, mv.ox + 2); mv.nx++) {
                    for (mv.ny = std::max(0, mv.oy - 2); mv.ny <= std::min(7, mv.oy + 2); mv.ny++) {
                        if (_holes.get(mv.nx, mv.ny)) continue;
                        if (_blobs.get(mv.nx, mv.ny) != -1) continue;
                        Strategy strategyCopy(*this); 
                        strategyCopy.applyMove(mv, player); 
                    
                        int score = strategyCopy.estimateScoreBoard(player);
                        
                        if (scoreMax < score) {
                            // strategyCopy._blobs.display();
                            std::cout<<"le score calculé est de :"<<score<<std::endl;
                            scoreMax = score;
                            bestmv = mv;
                        }
                    }
                }
            }
        }
    }

    // Save the best move found
    
    // // std::cout<<"#################################################################"<<std::endl;
    // // std::cout<<"l'eval finale de glouton est de : "<<scoreMax<<std::endl;
    // // std::cout<<"#################################################################"<<std::endl;
    _saveBestMove(bestmv);
    // std::cout << "The best score is: " << scoreMax << "\n";
}



//algo alpha beta qui marche pas !!!



int Strategy::mini(int depth, Uint16 player, Uint16 initialPlayer) {
    if (depth == 0) {
        return estimateScoreBoard(initialPlayer);
    }

    std::vector<movement> validmv;
    computeValidMoves(validmv, player);

    if (validmv.empty()) {
        return estimateScoreBoard(initialPlayer);
    }

    int eval = 9999;
    for (movement mv : validmv) {
        Strategy strategyCopy(*this);
        strategyCopy.applyMove(mv, player);
        int currentEval = strategyCopy.maxi(depth - 1, 1 - player, initialPlayer);
        eval = std::min(eval, currentEval);
    }
    return eval;
}



int Strategy::maxi(int depth, Uint16 player, Uint16 initialPlayer) {
    if (depth == 0) {
        return estimateScoreBoard(initialPlayer);
    }

    std::vector<movement> validmv;
    computeValidMoves(validmv, player);

    if (validmv.empty()) {
        return estimateScoreBoard(initialPlayer);
    }

    int eval = -9999;
    for (movement mv : validmv) {
        Strategy strategyCopy(*this);
        strategyCopy.applyMove(mv, player);
        int currentEval = strategyCopy.mini(depth - 1, 1 - player, initialPlayer);
        eval = std::max(eval, currentEval);
    }
    return eval;
}


int Strategy::MinMax(int depth, Uint16 player) {
    std::vector<movement> validmv;
    computeValidMoves(validmv, player);

    if (validmv.empty()) {
        std::cout << "Aucun coup valide\n";
        return estimateScoreBoard(player);
    }

    int bestEval = -9999;
    movement bestmv = validmv[0];

    for (movement mv : validmv) {
        Strategy strategyCopy(*this);
        strategyCopy.applyMove(mv, player);
        int eval = strategyCopy.mini(depth - 1, 1 - player, player);

        // std::cout << "Move (" << mv.ox << "," << mv.oy << ") -> ("
        //           << mv.nx << "," << mv.ny << ") | eval = " << eval << "\n";

        if (eval > bestEval) {
            bestEval = eval;
            bestmv = mv;
        }
    }

    // std::cout << "###############################\n";
    // std::cout << "BEST MOVE EVAL: " << bestEval << "\n";
    // std::cout << "###############################\n";

    _saveBestMove(bestmv);
    return bestEval;
}


int Strategy::miniAB(int depth, Uint16 player, int alpha, int beta, Uint16 initialPlayer) {
    if (depth == 0) {
        return estimateScoreBoard(initialPlayer);
    }

    std::vector<movement> validmv;
    computeValidMoves(validmv, player);

    if (validmv.empty()) {
        return estimateScoreBoard(initialPlayer);
    }

    for (movement mv : validmv) {
        Strategy strategyCopy(*this);
        strategyCopy.applyMove(mv, player);

        int currentEval = strategyCopy.maxiAB(depth - 1, 1 - player, alpha, beta, initialPlayer);
        beta = std::min(beta, currentEval);
        if (beta <= alpha)
            {
            // // _blobs.display();
            // // std::cout<<"le alpha est : "<<alpha<<std::endl;
            break;
            }
        
    }

    return beta;
}



int Strategy::maxiAB(int depth, Uint16 player, int alpha, int beta, Uint16 initialPlayer) {
    if (depth == 0) {
        return estimateScoreBoard(initialPlayer);
    }

    std::vector<movement> validmv;
    computeValidMoves(validmv, player);

    if (validmv.empty()) {
        return estimateScoreBoard(initialPlayer);
    }

    // int eval = -9999;

    for (movement mv : validmv) {
        Strategy strategyCopy(*this);
        strategyCopy.applyMove(mv, player);

        int currentEval = strategyCopy.miniAB(depth - 1, 1 - player, alpha, beta, initialPlayer);
        if(currentEval > alpha){
            alpha = currentEval;
        }
        if (alpha >= beta){
            break;
        }
        
    }

    return alpha;
}



int Strategy::computeBestMove(int depth, Uint16 player, int alpha, int beta) {

    std::vector<movement> validmv;
    computeValidMoves(validmv, player);
    if (validmv.empty()) {
        std::cout << "Aucun coup valide\n";
        return estimateScoreBoard(player);
    }

    movement bestmv = validmv[0];
    _saveBestMove(bestmv);
    int bestEval = -9999;

    #pragma omp parallel for
    for (movement mv : validmv) {

        Strategy strategyCopy(*this);
        strategyCopy.applyMove(mv, player);
        int eval = strategyCopy.miniAB(depth - 1, 1 - player, alpha, beta, player);

        // std::cout << "Move (" << mv.ox << "," << mv.oy << ") -> ("
        //           << mv.nx << "," << mv.ny << ") | eval = " << eval << "\n";

        if (eval > bestEval) {
            bestEval = eval;
            bestmv = mv;
            _saveBestMove(bestmv);
        }
    }


    // std::cout << "###############################\n";
    // std::cout << "BEST MOVE EVAL: " << bestEval << "\n";
    // std::cout << "###############################\n";

    // _saveBestMove(bestmv); // sauvegarde du meilleur coup trouvé dans le temps imparti
    return bestEval;
}

