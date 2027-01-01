#include <iostream>
#include <string>
#include<algorithm>
#include <vector>
using namespace std;

class box {
public:
    string name;
    int top, bottom;
    box(string n, int t, int b) : name(n), top(t), bottom(b) {}
};

vector<string> report(const vector<box>& boxes, int cut) {
    vector<box> sorted = boxes;
    sort(sorted.begin(),sorted.end(),
     [](const box& a, const box& b){return a.top<b.top;});
    auto it=upper_bound(sorted.begin(),sorted.end(), cut,
    [](int value, const box& a){return value<a.bottom;});

    if(it==sorted.begin()) return {};
    const box& found= *(it-1);
    bool ishighest= (it==sorted.end());

    if(cut<found.top || (ishighest && cut==found.top)) return {found.name};
    return{};
}



int failures = 0;

void check(const string& label, const vector<box>& boxes, int cut,
           const vector<string>& expected) {
    vector<string> got = report(boxes, cut);
    if (got == expected) {
        cout << "PASS " << label << " cut=" << cut << "\n";
        return;
    }
    failures++;
    cout << "FAIL " << label << " cut=" << cut << " got:";
    for (const string& s : got) cout << ' ' << s;
    cout << " expected:";
    for (const string& s : expected) cout << ' ' << s;
    cout << "\n";
}

int main() {
    // order is: name, top, bottom
    box ice("ice", 10, 0), fire("fire", 20, 10), air("air", 30, 20);

    vector<box> sorted{ice, fire, air};
    check("sorted", sorted, -1, {});
    check("sorted", sorted, 0, {"ice"});
    check("sorted", sorted, 4, {"ice"});
    check("sorted", sorted, 10, {"fire"});
    check("sorted", sorted, 20, {"air"});
    check("sorted", sorted, 30, {"air"});
    check("sorted", sorted, 35, {});

    vector<box> shuffled{air, ice, fire};
    check("shuffled", shuffled, 10, {"fire"});
    check("shuffled", shuffled, 30, {"air"});

    check("single", {ice}, 10, {"ice"});
    check("empty", {}, 5, {});

    cout << failures << " test(s) failed\n";
}