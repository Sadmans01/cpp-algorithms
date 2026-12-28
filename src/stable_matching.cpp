// Sadman Saquib
// Assignment: Gale-Shapley Algorithm Implementation

#include <iostream>
using namespace std;

const int N = 4;

void stable_marriage(int m[N][N], int w[N][N]) {
    //check if there is a man who is free
    //check if that man hasn't proposed to every woman

    //if both conditions are true, let him ask out highest ranking woman
    //if woman is free, they are together
    //if woman is not free, then
        //if woman prefers man2 then man stays free
        //if woman prefers man then man2 goes free and man are together
    
    //I need to keep track of who each woman is with, whether there are free men, and how many women each man has proposed to. 

    // keeps track of the currently single men
    int free_men = N;
    // keeps track of the man each woman is currently engaged to 
    int w_partner[N] = {0,0,0,0};
    // keeps track of how many women each man has proposed to
    int m_proposedTo[N] = {0,0,0,0};
    // keeps track of the currently taken men
    bool m_taken[N] = {false, false, false, false};

    //checks if there are free men
    while(free_men > 0){

        //goes through each man
        for(int i = 0;i<N;i++){
            //condition to see if man i is single
            if(m_taken[i] == false){
                m_proposedTo[i]++;
                // to know about the woman man i is proposing to. For the first iteration, woman will equal 2.  
                // first run, it'd be m[0 to 3][0]
                // second run, it'd be m[0 to 3 (if they aren't taken)][1]
                int woman = m[i][m_proposedTo[i]-1];
                //man i is immediately engaged to woman if she is single, man is considered taken and number of free men lowers by 1
                // woman-1 to change woman 1 to 4 to the index 0 to 3
                if(w_partner[woman-1] == 0){
                    // i + 1 to go to 0-3 of man to 1-4 of man
                    w_partner[woman-1] = i+1;
                    m_taken[i] = true;
                    free_men--;
                }else{
                    //we first need to know where man i and the man she is with are ranked
                    // if the man she's with is higher ranked, then he continues to stay engaged to her, 
                    // if not, the other man becomes her new partner and the man becomes single
                    int man1;
                    int man2;
                    for(int n = 0; n<N;n++){
                        // n is the ranking, where 0 is the highest
                        // i+1 represents man 1 to 4
                        // new man
                        if(i+1 == w[woman-1][n]){
                            man1 = n;
                        }
                        // the man she's with 
                        if(w_partner[woman-1] == w[woman-1][n]){
                            man2 = n;
                        }
                    }
                    
                    if(man1 < man2){
                        // the man that the woman was with is now single
                        cout << "Proposee " << woman << " rejects Proposer " << w_partner[woman-1] << endl;
                        m_taken[w_partner[woman-1]-1] = false;
                        // the woman's partner is the new man
                        w_partner[woman-1] = i+1;
                        m_taken[i] = true;
                    } else if (man1 > man2) {
                        cout << "Proposee " << woman << " rejects new Proposer " << i+1 << endl;
                    }
                }
            }
        }
        // prints out each round after the conflict arises 
        for(int i = 0; i<N;i++){
            cout << i+1 << " matches to " << w_partner[i]<< endl;
        }
        cout << endl;
    }

}

int main() {
    // men's preference
    int m[N][N] = {
        {2, 3, 4, 1},
        {1, 4, 2, 3},
        {1, 3, 4, 2},
        {2, 1, 3, 4}
    };

    // women's preference
    int w[N][N] = {
        {1, 3, 2, 4},
        {2, 1, 4, 3},
        {1, 3, 2, 4},
        {4, 1, 3, 2}
    };

    cout << "The evolution of given the Stable Marriage problem utilizing the Gale-Shapley Algorithm: " << endl << endl;

    // men propose, women reject
    cout << "Women        Men" << endl;
    stable_marriage(m, w);
    cout << endl << endl;

    // women propose, men reject
    cout << "Men          Women" << endl;
    stable_marriage(w, m);
    return 0;
}
