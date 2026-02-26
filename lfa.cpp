#include "lfa.h"
using namespace std;

string alfabet;
map<char, int> index_litere;
vector<string> elem;
int poz = 0;

automat_dfa cat(vector<automat_dfa>& argum) {
    int nr_arg = argum.size(), i, j, k, nr_starilor = 0, off, stare_noua, dest, stare_init_noua;
    vector<int> offset_stari(nr_arg);

    for(i = 0; i < nr_arg; i++) {
        offset_stari[i] = nr_starilor;
        nr_starilor += argum[i].nr_stari;
    }

    vector<vector<vector<int>>> tranz(nr_starilor, vector<vector<int>>(alfabet.size()));
    vector<vector<int>> e_stari(nr_starilor);
    set<int> starile_fin;

    for(i = 0; i < nr_arg; i++) {
        automat_dfa& dfa = argum[i];
        off = offset_stari[i];

        for(j = 0; j <dfa.nr_stari; j++) {
            stare_noua = off + j;
            for(k = 0; k < alfabet.size(); k++) {
                dest = dfa.tranzitii[j][k];
                if(dest != -1) tranz[stare_noua][k].push_back(off + dest);
            }

            if(dfa.stari_finale.count(j))
                if(i < nr_arg - 1) {
                    automat_dfa& dfa_obt = argum[i + 1];
                    stare_init_noua = offset_stari[i + 1] + dfa_obt.stare_init;
                    e_stari[stare_noua].push_back(stare_init_noua);
                } else starile_fin.insert(stare_noua);
        }
    }

    int initial = offset_stari[0] + argum[0].stare_init;

    return nfa_in_dfa(initial, starile_fin, tranz, e_stari);
}

automat_dfa comp(vector<automat_dfa>& argum) {
    automat_dfa comp = argum[0];
    int i;
    set<int> stari_fin;
    for(i = 0; i < comp.nr_stari; i++)
        if(comp.stari_finale.find(i) == comp.stari_finale.end()) stari_fin.insert(i);
    comp.stari_finale = stari_fin;
    return pt_minimize(comp);
}

automat_dfa pt_union(vector<automat_dfa>& argum) {
    int i, j, k, stare_initiala = 0, offset_automate = 1, nr_starilor = 1, stare_noua, dest_stare;

    for(i = 0; i < argum.size(); i++) nr_starilor += argum[i].nr_stari;

    vector<vector<vector<int>>> tranz(nr_starilor, vector<vector<int>>(alfabet.size()));
    vector<vector<int>> e_stari(nr_starilor);
    set<int> starile_fin;

    for(i = 0; i < argum.size(); i++) {
        automat_dfa& dfa = argum[i];
        e_stari[stare_initiala].push_back(offset_automate + dfa.stare_init);

        for(j = 0; j < dfa.nr_stari; j++) {
            stare_noua = offset_automate + j;

            if(dfa.stari_finale.count(j)) starile_fin.insert(stare_noua);

            for(k = 0; k < alfabet.size(); k++) {
                dest_stare = dfa.tranzitii[j][k];
                if(dest_stare != -1) tranz[stare_noua][k].push_back(offset_automate + dest_stare);
            }
        }
        offset_automate += dfa.nr_stari;
    }

    return nfa_in_dfa(stare_initiala, starile_fin, tranz, e_stari);
}

automat_dfa pt_minimize(automat_dfa& det) {
    vector<int> gasit, visited(det.nr_stari, -1);
    visited[det.stare_init] = 0;
    int i, n, j, k, stare_a, stare_b, destinatie_a, destinatie_b;
    queue<int> q;
    q.push(det.stare_init);

    while(!q.empty() ) {
        int stare_init = q.front();
        q.pop();
        gasit.push_back(stare_init);

        for(i = 0; i < alfabet.size(); i++) {
            int stare_noua = det.tranzitii[stare_init][i];
            if(visited[stare_noua] == -1 && stare_noua != -1) {
                visited[stare_noua] = 0;
                q.push(stare_noua);
            }
        }
    }

    n =gasit.size();
    for(i = 0; i < n; i++) visited[gasit[i]] = i;

    vector<int> part(n);
    int nr_categ = 0;
    bool stare_finala = false, stare_nefinala = false;

    for(i = 0; i < n; i++) {
        if(det.stari_finale.count(gasit[i])) {
            part[i] = 1;
            stare_finala = true;
        } else {
            part[i] = 0;
            stare_nefinala = true;
        }
    }
    if(stare_finala && stare_nefinala) nr_categ = 2;
    else nr_categ = 1;

    if(stare_finala && !stare_nefinala) {
        for(i = 0; i < n; i++) part[i] = 0;
        nr_categ = 1;
    }

    while(true) {
        vector<int> verif_part(n, -1);
        int verif_categ = 0;

        for(i = 0; i < n; i++) {
            if(verif_part[i] != -1) continue;
            verif_part[i] = verif_categ;
            for(j = i + 1; j < n; j++) {
                if(verif_part[j] != -1) continue;
                bool egal;
                if(part[i]  == part[j]) egal = true;
                else egal = false;

                if(egal) {
                    for(k = 0; k < alfabet.size(); k++) {
                        stare_a = det.tranzitii[gasit[i]][k], stare_b = det.tranzitii[gasit[j]][k];
                        destinatie_a = -1; destinatie_b = -1;
                        if(stare_a != -1) destinatie_a = part[visited[stare_a]];
                        if(stare_b != -1) destinatie_b = part[visited[stare_b]];

                        if(destinatie_a != destinatie_b) {
                            egal = false;
                            break;
                        }
                    }
                    if(egal) verif_part[j] = verif_categ;
                }
            }
            verif_categ++;
        }
        if(verif_categ == nr_categ) break;
        part = verif_part; nr_categ = verif_categ;
    }

    automat_dfa rez;
    rez.stare_init = part[visited[det.stare_init]];
    rez.nr_stari = nr_categ;
    rez.tranzitii.assign(nr_categ, vector<int>(alfabet.size(), -1));

    vector<bool> categ_fin(nr_categ, false);

    for(i = 0; i <n; i++) {
        int categ_curenta = part[i], starea_init = gasit[i];
        if( det.stari_finale.count(starea_init)) rez.stari_finale.insert(categ_curenta);

        if(!categ_fin[categ_curenta]) {
            for(k = 0; k < alfabet.size(); k++) {
                int target = det.tranzitii[starea_init][k];
                if(target != -1) rez.tranzitii[categ_curenta][k] = part[visited[target]];
            }
            categ_fin[categ_curenta] = true;
        }
    }
    return rez;
}

void equivalence(automat_dfa& d1, automat_dfa& d2) {
    int i, nr_d1 = d1.nr_stari, nr_d2 = d2.nr_stari, stare1, stare2;
    bool final1, final2;
    char c;
    queue<pair<int,int>> q;
    q.push({d1.stare_init, d2.stare_init});
    pair<int,int> curent;
    vector<vector<bool>> visited(nr_d1, vector<bool>(nr_d2,false));
    visited[d1.stare_init][d2.stare_init] = true;

    vector<vector<pair<int,int>>> pt_demonstratie(nr_d1, vector<pair<int,int>>(nr_d2,{-1,-1}));
    vector<vector<int>> litera(nr_d1, vector<int>(nr_d2, -1));

    while(!q.empty()) {
        curent = q.front();
        q.pop();
        stare1 = curent.first; stare2 = curent.second;
        final1 = d1.stari_finale.count(stare1); final2 = d2.stari_finale.count(stare2);

        if(final1 != final2) {
            cout << "NO\n";

            vector<char> cuv;
            int u = stare1, v = stare2;

            while(u != d1.stare_init || v != d2.stare_init) {
                c = litera[u][v];
                cuv.push_back(alfabet[c]);

                pair<int,int> p = pt_demonstratie[u][v];
                u = p.first; v = p.second;
            }

            for(i = cuv.size() - 1;i >= 0; i--) cout<<cuv[i];
            cout<<endl;

            if(final1) cout<<"YES ";
            else cout<<"NO ";

            if(final2) cout<<"YES"<<endl;
            else cout<<"NO"<<endl;
            return;
        }

        for(i = 0; i < alfabet.size(); i++) {
            int urm_u = d1.tranzitii[stare1][i], urm_v = d2.tranzitii[stare2][i];
            if(!visited[urm_u][urm_v]) {
                visited[urm_u][urm_v] = true;
                pt_demonstratie[urm_u][urm_v] = {stare1,stare2};
                litera[urm_u][urm_v] = i;
                q.push({urm_u,urm_v});
            }
        }
    }
    cout<<"YES"<<endl;
}

automat_dfa nfa_in_dfa(int stare_initiala, set<int>& starile_fin, vector<vector<vector<int>>>& tranz, vector<vector<int>>& e_stari) {
    automat_dfa dfa_obt;
    map<set<int>, int> map_stari;
    vector<int> s;
    queue<set<int>> q;
    int i, stare_curenta, index, stare_init;
    set<int> set_init, set_curent, set_final;
    set_init.insert(stare_initiala);

    queue<int> q_bfs;
    q_bfs.push(stare_initiala);

    while(!q_bfs.empty()) {
        stare_curenta = q_bfs.front();
        q_bfs.pop();

        for(int parc : e_stari[stare_curenta]) if(set_init.find(parc) == set_init.end()) {
            set_init.insert(parc);
            q_bfs.push(parc);
        }
    }
    q.push(set_init);

    map_stari[set_init] = 0;
    dfa_obt.stare_init = 0;
    dfa_obt.nr_stari = 0;

    while(!q.empty()) {
        set_curent = q.front();
        q.pop();

        int index_stare_curenta = map_stari[set_curent];
        if(dfa_obt.tranzitii.size() <= index_stare_curenta) dfa_obt.tranzitii.resize(index_stare_curenta + 1,vector<int>(alfabet.size(), -1));

        for(int stare_nfa : set_curent) if(starile_fin.count(stare_nfa)) {
            dfa_obt.stari_finale.insert(index_stare_curenta);
            break;
        }

        for(i = 0; i < alfabet.size(); i++) {
            set_final.clear();
            for(int stare_nfa : set_curent)
                for(int stare_urm : tranz[stare_nfa][i]) set_final.insert(stare_urm);

            for(int node : set_final) s.push_back(node);

            while(!s.empty()) {
                stare_init = s.back();
                s.pop_back();

                for(int dest : e_stari[stare_init]) if(set_final.find(dest) == set_final.end()) {
                    set_final.insert(dest);
                    s.push_back(dest);
                }
            }

            if(map_stari.find(set_final) == map_stari.end()) {
                index= map_stari.size();
                map_stari[set_final] = index;
                q.push(set_final);
            }

            dfa_obt.tranzitii[index_stare_curenta][i] = map_stari[set_final];
        }

        dfa_obt.nr_stari++;
    }

    return pt_minimize(dfa_obt);
}

automat_dfa dfa_cuvant(string s) {
    automat_dfa dfa;
    int i, garb = s.size() + 1;
    dfa.stare_init = 0;
    dfa.nr_stari = s.size() + 2;
    dfa.tranzitii.resize(dfa.nr_stari, vector<int>(alfabet.size(), garb));
    dfa.stari_finale = {(int)s.size()};

    for(i = 0; i < s.size(); i++) dfa.tranzitii[i][index_litere[s[i]]] = i + 1;

    for(i = 0; i < alfabet.size(); i++) {
        dfa.tranzitii[garb][i] = garb;
        dfa.tranzitii[s.size()][i] = garb;
    }
    return dfa;
}

vector<string> impartire_simboluri(string expr) {
    vector<string> rez;
    string caracter = "", sep;
    char c;
    int i;

    for(i = 0; i < expr.size(); i++) {
        c = expr[i];
        if(c == ' ') {
            if(caracter.length() > 0) {
                rez.push_back(caracter);
                caracter = "";
            }
        } else if(c == '(' || c == ')') {
            if(caracter.length() > 0) {
                rez.push_back(caracter);
                caracter = "";
            }
            sep = ""; sep += c; 
            rez.push_back(sep);
        } else caracter += c;
    }
    if(caracter.length() > 0) rez.push_back(caracter);
    return rez;
}

automat_dfa automat_gol() {
    automat_dfa dfa;
    dfa.stare_init = 0;
    dfa.tranzitii.resize(1, vector<int>(alfabet.size(), 0));   
    dfa.stari_finale = {};
    dfa.nr_stari = 1;
    return dfa;
}

automat_dfa comenzi() {
    string comanda = elem[poz++];
    vector<automat_dfa> argum;
    if(comanda == "NIL") return automat_gol();

    if(comanda == "(") {
        string com = elem[poz++];
        while(elem[poz] != ")") argum.push_back(comenzi());
        poz++;

        if(com == "CAT") return cat(argum);
        else if(com == "COMP") return comp(argum);
        else if(com == "UNION") return pt_union(argum);
    }
    return dfa_cuvant(comanda);
}

int main() {
    if(fopen("input.txt", "r")) {
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    }

    string interogare, rand, limbaj, cuv, def1, def2;
    int i, n, stare, urm;
    char c;
    bool ok;
    cin>>interogare>>alfabet;

    for(i = 0;i < alfabet.size(); i++) index_litere[alfabet[i]] = i;
    getline(cin, rand);

    if(interogare == "MEMBERSHIP") {
        getline(cin, limbaj);
        elem = impartire_simboluri(limbaj);
        poz = 0;
        automat_dfa main_dfa = comenzi();
        cin>>n;
        getline(cin, rand);

        while(n--) {
            getline(cin, cuv);
            stare = main_dfa.stare_init;
            ok = true;
            for(i = 0; i < cuv.size(); i++) {
                c = cuv[i];
                if(index_litere.find(c) == index_litere.end()) {
                    ok = false;
                    break;
                }

                urm = main_dfa.tranzitii[stare][index_litere[c]];

                if(urm == -1) {
                    ok = false;
                    break;
                }

                stare = urm;
            }

            if(ok && main_dfa.stari_finale.count(stare)) cout<<"YES"<<endl;
            else cout<<"NO"<<endl;
        }
    } else if(interogare == "EQUIVALENCE") {
        getline(cin, def1);
        getline(cin, def2);

        elem = impartire_simboluri(def1);
        poz = 0;

        automat_dfa dfa1 = comenzi();
        dfa1 = pt_minimize(dfa1);

        elem = impartire_simboluri(def2);
        poz = 0;

        automat_dfa dfa2 = comenzi();
        dfa2 = pt_minimize(dfa2);

        equivalence(dfa1, dfa2);
    }
}