#include <bits/stdc++.h>
using namespace std;
int main()
{
    // long long pancake;
    // std::cin >> pancake;
    // long long batches = (pancake * 2 + 3) / 4;
    // long long total_time = batches * 2;

    // std::cout << total_time;
    int n;
    cin >> n;
    vector<int> h(n), m(n), stay(n);
    char c;
    for (int i = 0; i < n; i++)
    {
        cin >> h[i] >> c >> m[i] >> c >> stay[i];
    }
    int start_hour = h[0], start_min = m[0];
    vector<int> time(n);
    time[0] = 0;
    for (int i = 1; i < n; i++)
    {
        time[i] = (h[i] - h[0]) * 60 + (m[i] - m[0]);
    }

    int next = 0;
    while (time.size() >= 2)
    {
        if (time[0] + stay[0] + next < time[1] + stay[1] + next)
        {
            next = time[0] + stay[0] + next;
            time.erase(time.begin());
            n--;
        }
        else if (time[0] + stay[0] + next > time[1] + stay[1] + next)
        {
            next = time[1] + stay[1] + next;
            time.erase(time.begin() + 1);
            n--;
        }
        else
        {
            next = time[1] + stay[1] + next;
            time.erase(time.begin());
            time.erase(time.begin());
            n -= 2;
        }
        if (time.size()>=2 && time[1] > next)
            next = time[1];
    }
    if (time.size() == 1)
    {
        next = max(next, time[0] + stay[0]);
    }
    if (next % 60 + start_min >= 60)
    {
        start_hour++;
        cout << next / 60 + start_hour << ":" << next % 60 + start_min - 60;
    }
    else
        cout << next / 60 + start_hour << ":" << next % 60 + start_min;
}