#include <iostream>
#include <limits>

using namespace std;

int main() {
    cout << "streamsize 的最大值: " << numeric_limits<streamsize>::max() << endl;
    cout << "streamsize 的最小值: " << numeric_limits<streamsize>::min() << endl;
    cout << "streamsize 的字节大小: " << sizeof(streamsize) << " bytes" << endl;
    
    // 比较其他类型
    cout << "\n其他类型的最大值比较:" << endl;
    cout << "int max: " << numeric_limits<int>::max() << endl;
    cout << "long max: " << numeric_limits<long>::max() << endl;
    cout << "long long max: " << numeric_limits<long long>::max() << endl;
    
    return 0;
}
