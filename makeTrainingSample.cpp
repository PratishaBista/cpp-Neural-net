#include <iostream>
#include <cmath>
#include <cstdlib>

using namespace std;

int main(){
    //random training sets for XOR (two inputs and one output)

    cout << "topology: 2 4 1" << endl;
    for(int i = 2000; i >= 0; --i){
        int n1 = (int)(2.0 * rand() / (RAND_MAX + 1.0));
        int n2 = (int)(2.0 * rand() / (RAND_MAX + 1.0));
        int t = n1 ^ n2; // should be 0 or 1
        cout << "in: " << n1 << " " << n2 << endl;
        cout << "out: " << t << ".0" << endl;
    }
}