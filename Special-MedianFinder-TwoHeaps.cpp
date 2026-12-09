#include <bits/stdc++.h>
using namespace std;
class MedianFinder {
    priority_queue<int>left;
    priority_queue<int, vector<int>,
    greater<int>>right;

    public:
    void addNum(int num){
        left.push(num);
        right.push(left.top());
        left.pop();
        if (right.size()>left.size()){
            left.push(right.top());
            right.pop();

        }
    }
    double findMediaan(){
        if (left.size()>right.size())
        return left.top();
        return (left.top()+right.top())/2.0;
    }
};
int main (){
    MedianFinder mf;
   
     mf.addNum(5); mf.addNum(2); mf.addNum(10); mf.addNum(4);
cout<< mf.findMediaan();
}
