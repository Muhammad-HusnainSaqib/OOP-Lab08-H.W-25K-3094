//YES, a friend function can overload +=, but it must:
//Take the left-hand object by reference
//Modify that object inside the function
//Because friend functions don’t have this pointer, we pass the object explicitly.
#include <iostream>
using namespace std;
class Number {
private:
    int value;
public:
    Number(int v) { value = v; }
    friend Number& operator+=(Number &obj, int x);
    void display() {
        cout << "Value: " << value << endl;
    }
};
Number& operator+=(Number &obj, int x) {
    obj.value += x;  
    return obj;
}
int main() {
    Number n(10);
    n += 5;  
    n.display(); 
}
