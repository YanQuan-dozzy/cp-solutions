/* 将数据复制粘贴到excel
step1: 按照日期排序，格式：yy/mm/dd hh:mm:ss
step2: 提取时间，公式：=TEXT(A1,"hh:mm:ss")，下拉填充
step3: 计算时长，公式：=B2-B1，下拉填充
step4: 合计时长，公式：=SUM(C1:C520)，格式：[h]:mm:ss
*/

#include <iostream>
using namespace std;

int main() {
    cout << 1417 * 3600 + 11 * 60 + 53;
    return 0;
}
