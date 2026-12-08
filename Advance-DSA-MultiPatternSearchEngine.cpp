#include <bits/stdc++.h>
using namespace std;
class AhoCorasick{
    struct Node{
        
            int next[26];
            int failure;
            long long visits;
            Node(){
                fill(next,next+26,-1);
                failure =0;
                visits=0;
            }
        };
         vector<Node>trie;
         vector<int>terminal;
         vector<int>bfsOrder;

         public:

         AhoCorasick(){
            trie.emplace_back();
         }
         void insertPattern(string pattern ){
            int node =0;
            for(char ch: pattern){
                int c=ch-'a';
                if(trie[node].next[c]==-1){
                    trie[node].next[c]=trie.size();
                    trie.emplace_back();
                }
                node=trie[node].next[c];
            }
            terminal.push_back(node);
         }
         void buildFailureLinks(){
            queue<int>q;
            for(int c=0;c<26;c++){
                int child=trie[0].next[c];
                if(child!=-1){
                    trie[child].failure=0;
                    q.push(child);
                }
                else{
                    trie[0].next[c]=0;
                }
            }
            bfsOrder.push_back(0);
            while(!q.empty()){
                int node=q.front();
                q.pop();
                bfsOrder.push_back(node);
                for(int c=0;c<26;c++){
                    int child=trie[node].next[c];
                    if(child!=-1){
                        int fail=trie[node].failure;
                        trie[child].failure=trie[fail].next[c];
                        q.push(child);
                    }
                    else{
                        trie[node].next[c]=trie[trie[node].failure].next[c];
                    }
                }
            }
         }
        void searchText(string text){
            int node=0;
            for(char ch:text){
                int c=ch-'a';
                node =trie[node].next[c];
                trie[node].visits++;
            }
            for(int i=(int )bfsOrder.size()-1;i>0;i--){
                int node =bfsOrder[i];
                int fail=trie[node].failure;
                trie[fail].visits+=trie[node].visits;
            }
        }
        void printResults(){
            cout<<"\nPattern Search Result";
            for(int i=0;i<(int )terminal.size();i++){
                cout<<"Pateern "<<i+1
                <<":"
                <<trie[terminal[i]].visits
                <<"occurrences\n";
            }
        }
        };
    
    
    int main (){
        string text;
        int n;
        cout<<"Enter text";
        cin>>text;
        cout<<"Enter number of patterns";
        cin>>n;
        AhoCorasick engine;
        cout<<"Enter pattern \n";
        for(int i=0;i<n;i++){
            string pattern;
            cin>>pattern;
            engine.insertPattern(pattern);
        }
        engine.buildFailureLinks();
        engine.searchText(text);
        engine.printResults();
        return 0;
    }
    
