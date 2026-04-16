//
//NO, it cannot access them without an object.
// Friend function
//Has access rights 
//But still needs an object instance 

#include <iostream>
using namespace std;
class Test {
private:
    int value;
public:
    Test(int v) {
        value = v;
    }
    friend void show(Test obj);
};
void show(Test obj) {
    cout << "Value = " << obj.value << endl;  
}
int main() {
    Test t(100);
    show(t);
}
