#include <bits/stdc++.h>
using namespace std;
class LRUCache {
    int cap;
    list<pair<int,int>>l;
unordered_map<int,list<pair<int,int>>::iterator>mp;
public:
LRUCache(int c):cap(c){}
int get(int key){
    if(!mp.count(key)) return -1;
    l.splice(l.begin(),l,mp[key]);
    return mp[key]->second;
}
void put(int key,int value){
    if(mp.count(key)){
        l.erase(mp[key]);
    }
    else if(l.size()==cap){
        mp.erase(l.back().first);
        l.pop_back();
    }
    l.push_front({key,value});
    mp[key]=l.begin();
}
};
int main (){
    LRUCache c(2);
    c.put(1,10);
    c.put(2,20);
    cout<<c.get(1);
}
