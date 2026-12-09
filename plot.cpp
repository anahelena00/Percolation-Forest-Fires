#include <cstdio>
#include <string>
#include <vector>
using namespace std;

#ifdef _WIN32
  #define POPEN  _popen
  #define PCLOSE _pclose
#else
  #define POPEN  popen
  #define PCLOSE pclose
#endif

void plotar(FILE *gp, string prefixo, vector<int> Ls,
            string ylabel, string saida, string yrange)
{
    string cores[3] = {"#7E1E9C", "#15B01A", "#38A5FF"};

    fprintf(gp, "reset\n");
    fprintf(gp, "set terminal pngcairo size 700,500 font 'Arial,14'\n");
    fprintf(gp, "set output '%s'\n", saida.c_str());
    fprintf(gp, "set grid lc rgb '#E8E8E8' lt 1\n");
    fprintf(gp, "set xrange [0:1]\n");
    fprintf(gp, "set yrange %s\n", yrange.c_str());
    fprintf(gp, "set xlabel 'p (probability of occupation)'\n");
    fprintf(gp, "set ylabel '%s'\n", ylabel.c_str());
    fprintf(gp, "set key top left reverse font 'Arial,14' spacing 1.4 samplen 2.0\n");

    if (prefixo == "agreg") {
        fprintf(gp, "set arrow 1 from 0.5927, graph 0 to 0.5927, graph 1 nohead lc rgb '#FFA500' dt 3 lw 3\n");
    }

    fprintf(gp, "plot ");
    for (int k = 0; k < (int)Ls.size(); k++) {
        if (k > 0) fprintf(gp, ", ");
        fprintf(gp, "'%s_L%d.dat' u 1:2 w p pt 7 ps 0.85 lc rgb '%s' t 'L=%-3d'",
                prefixo.c_str(), Ls[k], cores[k].c_str(), Ls[k]);
    }
    fprintf(gp, "\n");
    fprintf(gp, "set output\n");
    fflush(gp);

}

int main()
{
    vector<int> Ls;
    Ls.push_back(5);
    Ls.push_back(15);
    Ls.push_back(100);

    //use your path to gnuplot.exe
    FILE *gp = POPEN("\"C:\\Program Files\\gnuplot\\bin\\gnuplot.exe\"", "w");
    if (!gp) { printf("gnuplot not found\n"); return 1; }

    plotar(gp, "agreg",      Ls, "fraction with aggregate",      "g_agreg.png",      "[0:1]");
    plotar(gp, "tmin_todas", Ls, "tmin average / L (all)",    "g_tmin_todas.png", "[0:2.5]");
    plotar(gp, "tmin_agreg", Ls, "tmin average / L (aggregate)", "g_tmin_agreg.png", "[0.9:1.9]");
    plotar(gp, "ttotal",     Ls, "ttotal average",              "g_ttotal.png",     "[0:250]");

    PCLOSE(gp);
    return 0;
}