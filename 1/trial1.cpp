#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;

    vector<int> poolI(n), ind(m);
    for (int i = 0; i < n; i++)
        cin >> poolI[i];
    for (int i = 0; i < m; i++)
        cin >> ind[i];

    vector<int> poolII(n), pak(m);
    for (int i = 0; i < n; i++)
        cin >> poolII[i];
    for (int i = 0; i < m; i++)
        cin >> pak[i];

    vector<int> rankInd(m), rankPak(m);

    // Ranks for India
    for (int i = 0; i < m; i++)
    {
        int rank = 1, prevScore = -1;
        for (int j = 0; j < n; j++)
        {
            if (poolI[j] > ind[i])
            {
                if (poolI[j] != prevScore)
                    rank++;
                prevScore = poolI[j];
            }
            else
                break;
        }
        rankInd[i] = rank;
    }

    // Ranks for Pakistan
    for (int i = 0; i < m; i++)
    {
        int rank = 1, prevScore = -1;
        for (int j = 0; j < n; j++)
        {
            if (poolII[j] > pak[i])
            {
                if (poolII[j] != prevScore)
                    rank++;
                prevScore = poolII[j];
            }
            else
                break;
        }
        rankPak[i] = rank;
    }

    int betterIndia = 0, betterPak = 0;
    for (int i = 0; i < m; i++)
    {
        if (rankInd[i] < rankPak[i])
            betterIndia++;
        else if (rankPak[i] < rankInd[i])
            betterPak++;
    }

    if (betterIndia > betterPak)
    {
        cout << "INDIA " << betterIndia << " ";
        for (int i = 0; i < m; i++)
            cout << rankInd[i] << " ";
    }
    else if (betterPak > betterIndia)
    {
        cout << "PAKISTAN " << betterPak << " ";
        for (int i = 0; i < m; i++)
            cout << rankPak[i] << " ";
    }
    else
    {
        cout << "TIE " << betterIndia << " ";
        for (int i = 0; i < m; i++)
            cout << rankInd[i] << " ";
    }
    cout << endl;

    return 0;
}
