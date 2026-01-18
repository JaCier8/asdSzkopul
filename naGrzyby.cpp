#include <iostream>
#include <vector>
using namespace std;

#define MAX_VAL 1'000'000'000
#define MOD(x) ((x) % MAX_VAL)
#define NON_NEGATIVE(x) (x < 0 ? 0 : x)
#define REVERSED(col,i) (col-i-1)

struct Dane {
    vector<vector<int> > v;
    int kolumny;
    int wiersze;
    int iloscGrzybow;
    int grzybyDoZebrania;

    Dane() {
        cin >> wiersze >> kolumny >> grzybyDoZebrania >> iloscGrzybow;
        v = vector<vector<int> >(wiersze, vector<int>(kolumny));
        for (int i = 0; i < iloscGrzybow; i++) {
            int w, k;
            cin >> w >> k;
            v[w - 1][k - 1] = 1;
        }
    }
};

int naGrzyby(const Dane &d) {
    int const wiersze = d.wiersze;
    int const kolumny = d.kolumny;
    vector<vector<int> > las = d.v;
    int cel = d.grzybyDoZebrania;

    // Sprawdzamy czy da się uzbierać wystarczająco grzybów
    if (d.iloscGrzybow < cel) return 0;

    // Tworzymy trzywymiarowego dpka, który zapamiętuje ile mamy ścieżek
    // do tego miejsca dla różnych ilości zebranych grzybów
    vector<vector<vector<long> > > dp(cel + 1, vector<vector<long> >
                                     (wiersze, vector<long>(kolumny)));
    // Wypełniamy pierwszą kolumnę na zasadzie czy nad nią jest grzyb
    for (int g = 0; g <= cel; g++) {
        int grzyby = 0;
        for (int i = 0; i < wiersze; i++) {
            if (las[i][0]) grzyby++;
            if (grzyby >= g) dp[g][i][0] = 1;
        }
    }
    for (int j = 1; j < kolumny; j++) {
        long odGory[11][1000] = {};
        long odDolu[11][1000] = {};
        for (int g = 0; g <= cel; g++) {
            // Robimy tablice ilości możliwości od góry
            for (int i = 0; i < wiersze; i++) {
                // Dodajemy ścieżki od góry i przy tym od razu do dp żeby nie liczyć od boku
                if (i != 0) {
                    if (las[i][j] && g > 0) {
                        odGory[g][i] = odGory[g-1][i-1];
                    }
                    else {
                        odGory[g][i] = odGory[g][i-1];
                    }
                    dp[g][i][j] = MOD(dp[g][i][j] + odGory[g][i]);
                }
                // Dodajemy teraz od boku, ale już tylko do tablicy od góry
                if (las[i][j] && g > 0) odGory[g][i] = MOD(odGory[g][i] + dp[g-1][i][j-1]);
                else odGory[g][i] = MOD(odGory[g][i] + dp[g][i][j-1]);
            }
            // Dodajemy ścieżki od góry i od boku tym razem przed dp, żeby liczyć też te od boku
            for (int i = wiersze-1; i >= 0; i--) {
                if (i != wiersze-1) {
                    if (las[i][j] && g > 0) odDolu[g][i] = odDolu[g-1][i+1];
                    else odDolu[g][i] = odDolu[g][i+1];
                }
                // Tutaj od boku
                if (las[i][j] && g > 0) odDolu[g][i] = MOD(odDolu[g][i] + dp[g-1][i][j-1]);
                else odDolu[g][i] = MOD(odDolu[g][i] + dp[g][i][j-1]);
                dp[g][i][j] = MOD(dp[g][i][j] + odDolu[g][i]);
            }
        }
    }
    return dp[cel][wiersze - 1][kolumny - 1];
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    cout << naGrzyby(Dane());
    return 0;
}
