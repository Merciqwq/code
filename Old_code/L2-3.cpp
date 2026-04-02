#include <bits/stdc++.h>
#include <algorithm>
using namespace std;

map<long long, string> ticket_to_id;
unordered_map<string, vector<long long>> person_ticket;
unordered_set<long long> used_ticket;

int main() {
    int n;
    if (scanf("%d", &n) == EOF) return 0;

    for (int i = 0; i < n; i++) {
        char id_c[20];
        long long num;
        scanf("%s %lld", id_c, &num);
        string id_s = id_c;
        ticket_to_id[num] = id_s;
        person_ticket[id_s].push_back(num);
    }

    int m;
    scanf("%d", &m);
    while (m--) {
        int p;
        scanf("%d", &p);
        if (p == 1) {
            long long x;
            scanf("%lld", &x);
            auto it = ticket_to_id.lower_bound(x);
            if (it == ticket_to_id.end()) {
                printf("ERROR\n");
            } else {
                printf("%s\n", it->second.c_str());
                used_ticket.insert(it->first);
            }
        } else if (p == 2) {
            char now_c[20];
            scanf("%s", now_c);
            string now_s = now_c;
            
            auto it = person_ticket.find(now_s);
            if (it == person_ticket.end()) {
                printf("ERROR\n");
            } else {
                bool flag = true;
                for (long long tnum : it->second) {
                    if (used_ticket.count(tnum)) {
                        if (!flag) printf(" ");
                        printf("%lld", tnum);
                        flag = false;
                    }
                }
                printf("\n");
            }
        } else if (p == 3) {
            long long x;
            scanf("%lld", &x);
            auto it = ticket_to_id.find(x);
            if (it != ticket_to_id.end()) {
                printf("%s\n", it->second.c_str());
                used_ticket.insert(x);
            } else {
                printf("ERROR\n");
            }
        }
    }
    return 0;
}