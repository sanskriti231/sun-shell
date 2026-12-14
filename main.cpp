#include <iostream>
#include <bits/stdc++.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
using namespace std;


int main()
{
    string line;
    int last_status;
    for(;;)
    {
        cout<<"$> ";
        if(!getline(cin, line)) break;

        //tokenisation of input command
        string s;
        stringstream ss(line);
        vector<string> tokens;
        while(ss >> s){
            tokens.push_back(s);
        }

        //vector<string> to vector<char*> args
        vector<char*> args;
        for(auto &token: tokens)
        {
            args.push_back(token.data());
        }
        args.push_back(nullptr);

        if(tokens.empty()) continue;

        //creating child processes
        pid_t pid = fork();

        if(pid < 0) perror("fork");         //error in child process creation
        else if(pid == 0) {                 //child process
            execv(args[0], args.data());

            //runs only if execv fails
            perror(args[0]);
            _exit(127);
        }
        else{                               //parent process
            int status;
            waitpid(pid, &status, 0);

            if(WIFEXITED(status))
                last_status = WEXITSTATUS(status);
            cout << "DEBUG: last_status = " << last_status << endl;
        }

        // for(auto x: tokens) cout<<x<<" ";
        // cout<<endl;
    }

    return 0;
}