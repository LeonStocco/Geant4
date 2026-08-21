// $Id: CrosstalkGenerator.cc 94 2010-01-26 13:18:30Z adotti $
/**
 * @file CrosstalkGenerator.cc
 * @brief Cross talk simulation.
 *
 * @date 11 Dec 2009
 * @author adotti
 */

#include "CrosstalkGenerator.hh"

CrosstalkGenerator::CrosstalkGenerator(const double& xtalk , const int& dim) :
    firstNearXtalk(xtalk) ,
    dimension(dim) ,
    xtalk(dim) // Allocate the ROOT TMatrixDSym with the proper dimension
{
    Init();
}

void CrosstalkGenerator::Init() {
    // Initialize to an Identity matrix (1 on the diagonal, 0 elsewhere)
    for (int i = 0; i < dimension; ++i) {
        for (int j = 0; j < dimension; ++j) {
            xtalk(i, j) = (i == j) ? 1.0 : 0.0;
        }
    }

    // If dimension is 1 (no other strips) or xtalk==0, keep the Identity matrix and exit
    if (dimension == 1 || firstNearXtalk == 0.0) return;

    // Construct the crosstalk symmetric matrix for first-neighbor approximation
    for (int i = 0; i < dimension; ++i) {
        
        // Modify the main diagonal: Q'(i) = (1 - 2*f) * Q(i)
        xtalk(i, i) = 1.0 - 2.0 * firstNearXtalk;
        
        // Set the off-diagonals for the adjacent strips
        if (i < dimension - 1) {
            xtalk(i, i + 1) = firstNearXtalk;
            xtalk(i + 1, i) = firstNearXtalk;
        }
    }
}