#include <iostream>
using namespace std;

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// Pure raw-array bijective direct-address tables for full ASCII (0..255)
bool isIsomorphic(char s[], char t[]) {
    int n = strLen(s);
    int m = strLen(t);
    if (n != m) return false;

    int sToT[256];
    int tToS[256];
    for (int i = 0; i < 256; i++) {
        sToT[i] = -1;
        tToS[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int a = (unsigned char)s[i];
        int b = (unsigned char)t[i];

        if ((sToT[a] != -1 && sToT[a] != b) || (tToS[b] != -1 && tToS[b] != a)) {
            return false;
        }
        sToT[a] = b;
        tToS[b] = a;
    }
    return true;
}

int main() {
    char s1[] = "egg";
    char t1[] = "add";
    char s2[] = "foo";
    char t2[] = "bar";
    char s3[] = "paper";
    char t3[] = "title";
    char s4[] = "badc";
    char t4[] = "baba";

    cout << "egg vs add: " << (isIsomorphic(s1, t1) ? "true" : "false") << "\n";
    cout << "foo vs bar: " << (isIsomorphic(s2, t2) ? "true" : "false") << "\n";
    cout << "paper vs title: " << (isIsomorphic(s3, t3) ? "true" : "false") << "\n";
    cout << "badc vs baba: " << (isIsomorphic(s4, t4) ? "true" : "false") << "\n";
    return 0;
}
