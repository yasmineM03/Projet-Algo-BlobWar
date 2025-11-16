#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <chrono>
#include <iostream>

#include "strategy.h"
#include "shmem.h"

//! Display a move on console
void saveBestMoveToConsole(movement& m)
{
	cout<<"SAVE MOVE: "<<(Uint32)m.ox<<","<<(Uint32)m.oy<<" to "<<(Uint32)m.nx<<","<<(Uint32)m.ny<<endl;
}

//! Save a move to the shared memory with blobwar
void saveBestMoveToShmem(movement& m)
{
#ifdef DEBUG
	saveBestMoveToConsole(m);
#endif
	shmem_set(m);
}



void testPerformance(Strategy& strategy, Uint16 player, int depth) {
    auto start = std::chrono::high_resolution_clock::now();

    strategy.computeBestMove(depth, player, -9999, 9999);

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;

    std::cout << "Durée de computeBestMove (depth = " << depth << "): "
              << duration.count() << " ms" << std::endl;
}

void testPerformanceAverage(Strategy& strategy, Uint16 player, int depth, int iterations) {
    double totalDuration = 0.0;

    for (int i = 0; i < iterations; ++i) {
        auto start = std::chrono::high_resolution_clock::now();

        strategy.MinMax(depth, player);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        totalDuration += duration.count();

        std::cout << "Itération " << i + 1 << ": " << duration.count() << " ms" << std::endl;
    }

    double average = totalDuration / iterations;
    std::cout << "\nDurée moyenne de MinMax (depth = " << depth << ") sur "
              << iterations << " itérations : " << average << " ms" << std::endl;
}


/** Main of launchStrategy
 * This executable is called automatically by blobwar to compute IA moves.
 * The args should be:
 * - blobs (serialized)
 * - holes (serialized)
 * - current player (an int)
 */
int main(int argc, char **argv) {
	
#ifdef DEBUG
	cout << "Starting launchStrategy" << endl;
#endif
	if(argc != 4) {
		printf("Usage: ./launchStrategy blobs holes current_player\n");
		printf("	blobs is a serialized bidiarray<Sint16> containing the blobs\n");
		printf("	holes is a serialized bidiarray<bool> containing the holes\n");
		printf("	current_player is an int indicating which player should play\n");
		return 1;
	}
	int i = 1;
	
	bidiarray<Sint16> blobs = bidiarray<Sint16>::deserialize(argv[i++]);
	// blobs.display();
	bidiarray<bool> holes = bidiarray<bool>::deserialize(argv[i++]);
	//holes.display();
	Uint16 cplayer = atoi(argv[i++]);
	std::cout << "player: "<<cplayer<<std::endl;
	void (*func)(movement&) = saveBestMoveToShmem;
	
	shmem_init();
	func = saveBestMoveToShmem;

	// string test;
	// cin >> test;
	
	Strategy strategy(blobs, holes, cplayer, func);
	int alpha = -9999;
	int beta = 9999;
	// bool maxplayer = true;
	int depth = 6;
	// int initialDepth = depth;
	
	if(cplayer == 0){
		strategy.gloutonMove(cplayer);
	}
	else{
		// strategy.MinMax(depth,cplayer);
		strategy.computeBestMove(depth,cplayer,alpha, beta);
	}
	// strategy.computeBestMove(3,true);

	testPerformanceAverage(strategy, cplayer, 3, 100);


	return 0;
}




