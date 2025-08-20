#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <vector>
#include <cctype>
#include <regex>

using namespace std;
using std::cin;

// 统计某任务的正确和错误次数
void counter(const string& task_name, unsigned int* counters, unsigned int correct, unsigned int incorrect) {
    cout << "当前任务: " << task_name << "\n";
    cout << "请输入数字串（1表示没问题，2表示违规），输入 q 退出当前任务统计\n";
    string input;
    int sum_task = counters[correct] + counters[incorrect];
    while (cin >> input) {
        if (input == "q") break;
        
        bool valid = true;  // 标识符valid，分割输入阶段和计数阶段
        // 检查输入是否只包含1、2字符
        for (char c : input) {
            if (c != '1' && c != '2') {
                valid = false;
                break;
            }
        }
        
        if (!valid) {
            cout << "无效输入，请只输入包含1和2的数字串，或输入 q 退出。\n";
            continue;
        }
        
        // 处理数字串中的每个字符
        for (char c : input) {
            if (c == '1') {
                counters[correct]++;
                sum_task++;
            } else if (c == '2') {
                counters[incorrect]++;
                sum_task++;
            }
        }
        
        cout << "任务: " << task_name << "\n巡查数: " << sum_task
            << "    违规数: " << counters[incorrect] << '\n';
    }
    // 清理输入流
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// 从文件中读取任务信息和统计数据
bool loadTasksAndStatistics(string*& task_name, unsigned int*& counters, int& tasks) {
    // 获取当前时间作为文件名
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    // 创建文件路径和文件名
    char directory[100];
    sprintf(directory, "D:\\学习工作\\实习\\%02d%02d\\", 
            1 + ltm->tm_mon, ltm->tm_mday);
    
    char filename[200];
    sprintf(filename, "%s统计汇总_%02d%02d.txt", 
            directory,
            1 + ltm->tm_mon, ltm->tm_mday);
    
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false; // 文件不存在
    }
    
    cout << "发现已存在的统计文件: " << filename << "\n";
    cout << "正在读取任务信息和统计数据...\n";
    
    string line;
    vector<string> task_names;
    vector<unsigned int> task_counters;
    
    // 跳过文件头信息，找到分隔线
    while (getline(inFile, line)) {
        if (line.find("----------") != string::npos) {
            break;
        }
    }
    
    /*
    ----
    看到这里
    */

    // 读取任务信息和统计数据
    while (getline(inFile, line)) {
        // 使用正则表达式解析任务行：任务 X: 任务名称
        regex task_pattern(u8"任务 (\\d+): (.+)");
        smatch task_match;
        
        if (regex_search(line, task_match, task_pattern)) {
            string taskName = task_match[2].str(); // 获取任务名称
            task_names.push_back(taskName);
            
            // 读取下一行的统计数据
            if (getline(inFile, line)) {
                // 使用正则表达式解析统计数据：巡查数: X    违规数: Y
                regex stats_pattern(u8"巡查数: (\\d+).*违规数: (\\d+)");
                smatch stats_match;
                
                if (regex_search(line, stats_match, stats_pattern)) {
                    try {
                        unsigned int total_count = stoi(stats_match[1].str());
                        unsigned int incorrect_count = stoi(stats_match[2].str());
                        unsigned int correct_count = total_count - incorrect_count;
                        
                        task_counters.push_back(correct_count);     // 正确次数
                        task_counters.push_back(incorrect_count);   // 错误次数
                        
                        cout << "成功解析任务: " << taskName << " (总数=" << total_count 
                             << ", 违规=" << incorrect_count << ", 正确=" << correct_count << ")\n";
                    }
                    catch (const std::exception& e) {
                        cout << "数字转换失败: " << e.what() << "\n";
                        task_counters.push_back(0);
                        task_counters.push_back(0);
                    }
                } else {
                    cout << "统计数据格式不匹配: " << line << "\n";
                    task_counters.push_back(0);
                    task_counters.push_back(0);
                }
            }
        }
    }
    
    inFile.close();
    
    // 如果成功读取到数据
    if (!task_names.empty()) {
        tasks = task_names.size();
        
        // 分配内存
        task_name = new string[tasks];
        counters = new unsigned int[2 * tasks]();
        
        // 复制数据
        for (int i = 0; i < tasks; i++) {
            task_name[i] = task_names[i];
        }
        
        for (size_t i = 0; i < task_counters.size(); i++) {
            counters[i] = task_counters[i];
        }
        
        cout << "成功读取 " << tasks << " 个任务的数据！\n\n";
        return true;
    }
    
    return false;
}

// 输出所有任务的统计汇总
void summary(const string* task_name, unsigned int* counters, int tasks) {
    // 获取当前时间作为文件名
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    // 创建文件路径和文件名
    char directory[100];
    sprintf(directory, "D:\\学习工作\\实习\\%02d%02d\\", 
            1 + ltm->tm_mon, ltm->tm_mday);  // 目录名：如0805
    
    char filename[200];
    sprintf(filename, "%s统计汇总_%02d%02d.txt", 
            directory,
            1 + ltm->tm_mon, ltm->tm_mday  // 月日格式：如0805
            );
    
    // 创建输出文件流
    ofstream outFile(filename);
    
    cout << "\n任务统计汇总:\n";
    if (outFile.is_open()) {
        outFile << "任务统计汇总\n";
        outFile << "生成时间: " << 1900 + ltm->tm_year << "年" 
                << 1 + ltm->tm_mon << "月" << ltm->tm_mday << "日 "
                << ltm->tm_hour << ":" << ltm->tm_min << ":" << ltm->tm_sec << "\n\n";
    }
    
    unsigned int total = 0;
    unsigned int total_incorrect = 0;
    for (int i = 0; i < tasks; i++) {
        total += counters[2 * i] + counters[2 * i + 1];
        total_incorrect += counters[2 * i + 1];
    }
    
    cout << "总巡查数: " << total << "    总违规数: " << total_incorrect << '\n';
    cout << "----------\n";
    
    if (outFile.is_open()) {
        outFile << "总巡查数: " << total << "    总违规数: " << total_incorrect << "\n";
        outFile << "----------\n";
    }
    
    for (int i = 0; i < tasks; i++) {
        unsigned int task_total = counters[2 * i] + counters[2 * i + 1];
        cout << "任务 " << i + 1 << ": " << task_name[i] << "\n";
        cout << "巡查数: " << task_total << "    违规数: " << counters[2 * i + 1] << '\n';
        
        if (outFile.is_open()) {
            outFile << "任务 " << i + 1 << ": " << task_name[i] << "\n";
            outFile << "巡查数: " << task_total << "    违规数: " << counters[2 * i + 1] << "\n";
        }
    }
    
    if (outFile.is_open()) {
        outFile.close();
        cout << "\n统计结果已保存到文件: " << filename << "\n";
    } else {
        cout << "\n警告: 无法创建文件保存统计结果到 " << filename << "\n";
        cout << "请确保目录 " << directory << " 存在且有写入权限\n";
    }
}

int main() {
    int tasks;
    string* tasks_name = nullptr;
    unsigned int* counters = nullptr;
    
    // 首先尝试读取已存在的统计文件
    if (loadTasksAndStatistics(tasks_name, counters, tasks)) {
        cout << "已加载今日的任务和统计数据，可以继续添加新的记录。\n";
        // 显示当前统计情况
        summary(tasks_name, counters, tasks);
    } else {
        cout << "未找到今日的统计文件，需要手动输入任务信息。\n\n";
        
        // 手动输入任务信息
        cout << "请输入任务数量: ";
        while (!(cin >> tasks) || tasks <= 0) {
            cout << "请输入一个正整数: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        tasks_name = new string[tasks];
        counters = new unsigned int[2 * tasks](); // 初始化为0

        cout << "请依次输入每个任务的名称:\n";
        for (int i = 0; i < tasks; i++) {
            cout << "任务 " << i + 1 << ": ";
            cin >> tasks_name[i];
        }
        
        cout << "将创建新的统计记录。\n";
    }

    string input;
    int opt;

    cout << "\n输入当前任务编号（1 ~ " << tasks << "），输入 -1 查看统计，输入 q 退出:\n";
    while (true) {
        cin >> input;
        if (input == "q") break;
        if (input == "-1") {
            summary(tasks_name, counters, tasks);
            cout << "\n输入当前任务编号（1 ~ " << tasks << "），输入 -1 查看统计，输入 q 退出:\n";
            continue;
        }
        try {
            opt = stoi(input);
        }
        catch (...) {
            cout << "无效输入，请输入有效的编号。\n";
            continue;
        }
        if (opt < 0 || opt > tasks) {
            cout << "编号超出范围，请重新输入。\n";
            continue;
        }
        opt -= 1;
        counter(tasks_name[opt], counters, 2 * opt, 2 * opt + 1);
        cout << "\n输入当前任务编号（1 ~ " << tasks<< "），输入 -1 查看统计，输入 q 退出:\n";
    }

    summary(tasks_name, counters, tasks);

    delete[] tasks_name;
    delete[] counters;
    return 0;
}