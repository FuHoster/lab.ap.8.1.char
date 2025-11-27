#include <iostream>
#include <cstring>  
#include <string>    
using namespace std;

void countC(const char s[], int cnt[5]) {
    const char keys[6] = "BASIC";
    size_t n = strlen(s);

    for (int i = 0; i < 5; ++i) cnt[i] = 0;

    for (size_t i = 0; i < n; ++i) {
        for (int k = 0; k < 5; ++k) {
            if (s[i] == keys[k]) ++cnt[k];
        }
    }
}


bool replaceC_safe(const char s[], char result[], size_t result_size) {
    const char* from = "BASIC";
    const char* to = "Delphi";
    size_t from_len = strlen(from);

    const char* pos = s;
    const char* found;

    string res;

    while ((found = strstr(pos, from)) != nullptr) {
        res.append(pos, found - pos);
        res.append(to);
        pos = found + from_len;
    }
    res.append(pos);

    if (res.size() + 1 > result_size) {
        return false;
    }

#if defined(_MSC_VER)
    strcpy_s(result, result_size, res.c_str());
#else
    strncpy(result, res.c_str(), result_size - 1);
    result[result_size - 1] = '\0';
#endif

    return true;
}

int main() {
    const char s[] = "BASIC is older than BASIC but BASIC was popular";

    int cnt[5];
    countC(s, cnt);
    cout << "pidrakhunok function char[]:" << endl;
    cout << "B=" << cnt[0] << " A=" << cnt[1]
        << " S=" << cnt[2] << " I=" << cnt[3]
        << " C=" << cnt[4] << endl;

    const size_t BUF_SIZE = 1024;
    char replaced[BUF_SIZE];

    bool ok = replaceC_safe(s, replaced, BUF_SIZE);
    if (!ok) {
        cout << "error: not enough memory." << endl;
    }
    else {
        cout << "rezultat zaminy char[]:" << endl;
        cout << replaced << endl;
    }

    return 0;
}
