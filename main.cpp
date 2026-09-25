#include <iostream>
using namespace std;

int main()
{
    string line;
    for(;;)
    {
        cout<<"$> ";
        if(!getline(cin, line)) break;
    }

    return 0;
}