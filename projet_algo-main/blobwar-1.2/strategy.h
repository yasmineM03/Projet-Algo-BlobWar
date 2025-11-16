#ifndef __STRATEGY_H
#define __STRATEGY_H

#include "common.h"
#include "bidiarray.h"
#include "move.h"



class Strategy {

private:
    //! array containing all blobs on the board
    bidiarray<Sint16> _blobs;
    //! an array of booleans indicating for each cell whether it is a hole or not.
    const bidiarray<bool>& _holes;
    //! Current player
    Uint16 _current_player;
    
    //! Call this function to save your best move.
    //! Multiple call can be done each turn,
    //! Only the last move saved will be used.
    void (*_saveBestMove)(movement&);

public:
     void undoMove(const movement& mv);
        // Constructor from a current situation
    Strategy (bidiarray<Sint16>& blobs, 
              const bidiarray<bool>& holes,
              const Uint16 current_player,
              void (*saveBestMove)(movement&))
            : _blobs(blobs),_holes(holes), _current_player(current_player), _saveBestMove(saveBestMove)
        {
        }
    
            
        // Copy constructor
    Strategy (const Strategy& St)
            : _blobs(St._blobs), _holes(St._holes),_current_player(St._current_player) 
        {}
    
        // Destructor
    ~Strategy() {}
    
        /** 
         * Apply a move to the current state of blobs
         * Assumes that the move is valid
         */
    void applyMove (const movement& mv,Uint16 player);

        /**
         * Compute the vector containing every possible moves
         */
    vector<movement>& computeValidMoves (vector<movement>& valid_moves,Uint16 player) const;
        /**
         * Estimate the score of the current state of the game
         */
    Sint32 estimateCurrentScore (movement mv,Uint16 player) const;

        /**
         * Find the best move.
         */
    void defaultMove ();
    // int computeBestMove (int,bool,int alpha, int beta);
    int computeBestMove (int depth,Uint16 player,int alpha, int beta);
    int MinMax (int depth,Uint16 player);
    void gloutonMove (Uint16 player);
    int estimateScoreBoard (Uint16 player);
    int maxiAB(int depth, Uint16 player, int alpha, int beta, Uint16 initialPlayer);
    int miniAB(int depth, Uint16 player, int alpha, int beta, Uint16 initialPlayer);
    int maxi(int depth, Uint16 player,  Uint16 initialPlayer);
    int mini(int depth, Uint16 player,  Uint16 initialPlayer);
};

#endif
