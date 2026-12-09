#include <iso646.h>
#include <iostream>
#include <math.h>
#include <stdlib.h>
#include "latticeview.h"
#include <vector>
#include "drand48.h"
#include "queima.cpp"
#include <fstream>
#include <cstdio>
#include <string>

using namespace std;

#define white 0            // Empty
#define green 1            // Tree (can burn)
#define red 2              // Burning this step
#define black 3            // Already burned

#define ImageWidth 1000  //image width
#define ImageHeight 1000 //image height

// function in queima.cpp
int queimar (vector<int>&, int, int&);

int main ()
{

  int N = 100;                 // side of the grid (now a variable)
  vector<int> box(N*N);

  int indice;

  double z;
  double p = 0.70;

  int tmin=0, ttotal =0;
  bool agreg=false;

  int amostras;
  int samples=100; // samples per value of p

  for (indice=0; indice<N*N; indice++){
    z = drand48();

    if (z<p) {
      box[indice] =green;
    }
    else{
      box[indice]=white;
    }
  }
  Print_lattice (box.data(), N, N, ImageWidth, ImageHeight, "initial configuration.ppm");

  ttotal = queimar(box, N, tmin); //makes the changes on the memory address of box and returns ttotal
  agreg = (tmin>0);

  if (!agreg) {
    std::cout << "The minimum path is 0 because there is no aggregate" << endl;
  }
  else {
    std::cout << "The minimum path is " << tmin << endl;
  }

  Print_lattice (box.data(), N, N, ImageWidth, ImageHeight, "final configuration.ppm");
  std::cout << "The number of time steps until the fire stops completely is " << ttotal << endl;


  int tamanhos[3] = {5, 15, 100};   // the L values you want
  int max_ip = 100;
  int bar_width = 30;

  for (int iL=0; iL<3; iL++){

    N = tamanhos[iL];
    box.resize(N*N);

    //create and open .dat files for ouput
    string L = to_string(N);
    ofstream f_agreg ("agreg_L"      + L + ".dat");
    ofstream f_tmin_t("tmin_todas_L" + L + ".dat");
    ofstream f_tmin_a("tmin_agreg_L" + L + ".dat");
    ofstream f_ttot  ("ttotal_L"     + L + ".dat");

    f_agreg  << "# p  fraq_agreg\n";
    f_tmin_t << "# p  tmin_medio/L (all samples)\n";
    f_tmin_a << "# p  tmin_medio/L (only samples with aggregate)\n";
    f_ttot   << "# p  ttotal_medio\n";

    for (int ip=0; ip<=100; ip++){
      p = ip*0.01;

      double agregados=0;
      double sumtmin=0;
      double sumttotal=0;

      for (amostras=0; amostras<samples; amostras++){

        for (indice=0; indice<N*N; indice++){
          z = drand48();
          if (z<p) box[indice]=green;
          else     box[indice]=white;
        }

        ttotal = queimar(box, N, tmin);

        sumttotal += ttotal;
        if (tmin>0){
          agregados += 1;
          sumtmin += tmin+1;
        }
      }

      f_agreg  << p << " " << agregados/samples << "\n";
      f_tmin_t << p << " " << (sumtmin + (samples - agregados))/(samples*N) << "\n";

      if (agregados>0) f_tmin_a << p << " " << sumtmin/(agregados*N) << "\n";
      else             f_tmin_a << p << " " << 0 << "\n";

      f_ttot   << p << " " << sumttotal/samples << "\n";

      // Progress bar
      double frac = static_cast<double>(ip) / max_ip;
      int filled = static_cast<int>(frac * bar_width);
      cout << "\rL=" << L << " [";
      for (int b = 0; b < bar_width; b++) {
        if (b < filled) cout << '#';
        else            cout << '-';
      }
      cout << "] " << static_cast<int>(frac * 100.0) << "% (p=" << p << ")" << flush;
    }
    cout << endl;

    f_agreg.close(); f_tmin_t.close(); f_tmin_a.close(); f_ttot.close();
  }

  return 0;
}