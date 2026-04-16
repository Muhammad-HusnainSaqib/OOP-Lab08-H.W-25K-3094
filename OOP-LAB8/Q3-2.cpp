//YES, friend functions are actually ideal for this.
//Member functions require object on left side
//Friend functions allow both sides flexibility
#include <iostream>
using namespace std;
class Number {
private:
    int value;
public:
    Number(int v) { value = v; }
    friend Number operator+(const Number &obj, int x);

    void display() {
        cout << value << endl;
    }
};
Number operator+(const Number &obj, int x) {
    return Number(obj.value + x);
}
int main() {
    Number n(10);
    Number result = n + 5;  
    result.display();       
}
