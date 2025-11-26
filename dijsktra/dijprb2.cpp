#include<bits/stdc++.h>
using namespace std;

const int N = 5000 + 5;
vector<pair<int,int>> v[N];
long long dst[N], dst2[N];

void dijkstra_second_best(int src, int n)
{
    queue<pair<int,long long>> q;

    dst[src] = 0;
    dst2[src] = LLONG_MAX;

    q.push({src,0});

    while(!q.empty())
    {
        pair<int,long long> P = q.front();
        q.pop();

        int parNode = P.first;
        long long parCost = P.second;

        if(parCost > dst2[parNode]) continue;

        for(pair<int,int> child : v[parNode])
        {
            int childNode = child.first;
            long long childCost = child.second;
            long long newCost = parCost + childCost;

            if(newCost < dst[childNode])
            {
                dst2[childNode] = dst[childNode];
                dst[childNode] = newCost;
                q.push({childNode, newCost});
            }

            else if(newCost > dst[childNode] && newCost < dst2[childNode])
            {
                dst2[childNode] = newCost;
                q.push({childNode, newCost});
            }
        }
    }
}

int main()
{
    int T;
    cin >> T;
    for(int cs = 1; cs <= T; cs++)
    {
        int n, r;
        cin >> n >> r;

        for(int i=1;i<=n;i++) v[i].clear();

        while(r--)
        {
            int a,b,c;
            cin >> a >> b >> c;
            v[a].push_back({b,c});
            v[b].push_back({a,c});
        }

        for(int i=1;i<=n;i++)
        {
            dst[i] = LLONG_MAX;
            dst2[i] = LLONG_MAX;
        }

        dijkstra_second_best(1, n);

        cout << "Case " << cs << ": " << dst2[n] << endl;
    }

    return 0;
}
