#include <iostream>
#include <vector>
using namespace std;

const int N = 1005;

int n, m;
int roditelj[N], rang[N];
vector<vector<int> > graf;

int trazenje(int x) {
    if (roditelj[x] == x) 
		return x;
    return roditelj[x] = trazenje(roditelj[x]);
}

void spoji(int x, int y) {
    x = trazenje(x);
    y = trazenje(y);
    
    if (x == y) 
		return;
    if (rang[x] < rang[y]) 
		swap(x, y);
		
    roditelj[y] = x;
    if (rang[x] == rang[y]) 
		rang[x]++;
}

void boruvka() {
    int brojDrveca = n;
    int tezinaMRS = 0;
    vector<int> najlaksi(n, -1);
    
    while (brojDrveca > 1) {
        for (int i = 0; i < m; i++) {
            int v = graf[i][0];
			int w = graf[i][1];
			int t = graf[i][2];
            int skup1 = trazenje(v);
			int skup2 = trazenje(w);
            if (skup1 != skup2) {
                if (najlaksi[skup1] == -1 || t < graf[najlaksi[skup1]][2]) {
                    najlaksi[skup1] = i;
                }
                if (najlaksi[skup2] == -1 || t < graf[najlaksi[skup2]][2]) {
                    najlaksi[skup2] = i;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            if (najlaksi[i] != -1) {
                int v = graf[najlaksi[i]][0];
				int w = graf[najlaksi[i]][1];
				int t = graf[najlaksi[i]][2];
            	int skup1 = trazenje(v);
				int skup2 = trazenje(w);
                if (skup1 != skup2) {
                    tezinaMRS += w;
                    spoji(skup1, skup2);
                    cout << "Brid " << v << "-" << w << " tezine " << t << " ukljucen u MRS" << endl;
                    brojDrveca--;
                }
            }
        }
        najlaksi.assign(n, -1);
    }
    cout << "Tezina MRS iznosi: " << tezinaMRS << endl;
}
    
int main() {
	cin >> n >> m;
    graf.resize(m);
    
    for (int i = 0; i < m; i++) {
        int v, w, t;
        cin >> v >> w >> t;
        graf[i].push_back(v);
		graf[i].push_back(w);
		graf[i].push_back(t);
    }
    
    for (int i = 0; i < n; i++) {
        roditelj[i] = i;
        rang[i] = 0;
    }
    
    boruvka();
    
    return 0;
}
