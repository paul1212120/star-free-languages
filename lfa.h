#include <iostream>
#include <queue>
#include <map>
#include <set>
using namespace std;

struct automat_dfa {
    int stare_init;
    vector<vector<int>> tranzitii;    
    set<int> stari_finale;
    int nr_stari;
};

automat_dfa cat(vector<automat_dfa>& argum);
automat_dfa comp(vector<automat_dfa>& argum);
automat_dfa pt_union(vector<automat_dfa>& argum);
automat_dfa pt_minimize(automat_dfa& det);
void equivalence(automat_dfa& d1, automat_dfa& d2);
automat_dfa nfa_in_dfa(int stare_initiala, set<int>& starile_fin, vector<vector<vector<int>>>& tranz, vector<vector<int>>& e_stari);
automat_dfa dfa_cuvant(string s) ;
vector<string> impartire_simboluri(string expr);
automat_dfa automat_gol();
automat_dfa comenzi() ;