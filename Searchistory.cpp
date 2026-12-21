#include <iostream>
#include <string>
#include "Stack.cpp"
using namespace std;
class Searchistory{
private:
    Stack<string> S;
public:
    void addsearch(string key){

    S.push(key);
    }
    void showhistory(){
    if (S.isempty()){
        cout<<"no search history"<<endl;
        return;
    }
    S.display();

    }
void clearhistory(){
if (S.isempty()){
    cout<<"search history is already empty"<<endl;
    return;
}
    
    while(!S.isempty())
        {
            S.pop();
        }
    cout<<"search history cleared"<<endl;

}
};

