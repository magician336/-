#include <iostream>
#include <string>
#include <regex>

using namespace std;

int main() {
    // 测试任务行匹配
    string task_line = "任务 1: 医疗器械产品注册证已过期";
    regex task_pattern(u8"任务 (\\d+): (.+)");
    smatch task_match;
    
    if (regex_search(task_line, task_match, task_pattern)) {
        cout << "任务匹配成功!" << endl;
        cout << "任务编号: " << task_match[1].str() << endl;
        cout << "任务名称: " << task_match[2].str() << endl;
    } else {
        cout << "任务匹配失败!" << endl;
    }
    
    // 测试统计行匹配
    string stats_line = "巡查数: 53    违规数: 1";
    regex stats_pattern(u8"巡查数: (\\d+).*违规数: (\\d+)");
    smatch stats_match;
    
    if (regex_search(stats_line, stats_match, stats_pattern)) {
        cout << "统计匹配成功!" << endl;
        cout << "巡查数: " << stats_match[1].str() << endl;
        cout << "违规数: " << stats_match[2].str() << endl;
    } else {
        cout << "统计匹配失败!" << endl;
    }
    
    return 0;
}
