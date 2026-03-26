#include <iostream>
#include <string>
#include <limits>
#include "Compress.h"
#include "Huffman.h"
#include "Decompress.h"
using namespace std;

//处理用户输入的路径，去除首尾空白和成对的引号
static void NormalizePath(string &s)
{
    // 去除首尾空白
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) { s.clear(); return; }
    size_t end = s.find_last_not_of(" \t\r\n");
    s = s.substr(start, end - start + 1);

    // 去掉成对的双引号或单引号
    if (s.size() >= 2 && ((s.front() == '"' && s.back() == '"') || (s.front() == '\'' && s.back() == '\'')))
    {
        s = s.substr(1, s.size() - 2);
    }
}

int main()
{
    cout << "=========Huffman文件压缩/解压缩=======" << endl;
    cout << "1.压缩文件" << endl;
    cout << "2.解压文件" << endl;
    cout << "请选择操作（输入1或2）：";
    int choice;
    if (!(cin >> choice)) {
        cout << "输入无效，程序退出。" << endl;
        return 0;
    }

    // 清掉 choice 后残留的换行，便于使用 getline 读取完整路径（含空格）
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string filename;
    if (choice == 1) {
        cout << "请输入要压缩的文件名：";
        std::getline(cin, filename);
        NormalizePath(filename);
        if (filename.empty()) {
            cout << "文件名为空，操作取消。" << endl;
        } else {
            if (Compress(filename.c_str()) == 1) {
                cout << "\n压缩完成！" << endl;
            }
            else {
                cout << "\n压缩失败" << endl;
            }
        }
    }
    else if (choice == 2)
    {
        cout << "请输入要解压的文件名：";
        std::getline(cin, filename);
        NormalizePath(filename);
        if (filename.empty()) {
            cout << "文件名为空，操作取消。" << endl;
        } else {
            if (Decompress(filename.c_str()) == 1) {
                cout << "\n解压缩完成！" << endl;
            }
            else {
                cout << "\n解压缩失败" << endl;
            }
        }
    }
    else {
        cout << "无效的选择，请重新运行程序并选择1或2。" << endl;
    }

    return 0;
}