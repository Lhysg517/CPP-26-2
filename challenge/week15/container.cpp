#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <map>
using namespace std;

int main()
{
    vector<string> students = {
        "Kim", "Lee", "Park", "Kim", "Choi", "Lee"
    };

    queue<string> q;
    stack<string> st;
    set<string> s;
    map<string, int> m;

    // TODO 1: 각 컨테이너에 데이터 저장
    for (auto name : students)
    {
        q.push(name);
        st.push(name);
        s.insert(name);
        m[name]++;
    }

    // TODO 2: 각 컨테이너의 데이터를 출력

    // vector 출력
    cout << "[vector] 전체 신청 기록" << endl;
    for (auto name : students)
    {
        cout << name << " ";
    }
    cout << endl << endl;

    // queue 출력
    cout << "[queue] 신청 순서대로 처리" << endl;
    while (!q.empty())
    {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl << endl;

    // stack 출력
    cout << "[stack] 최근 신청부터 처리" << endl;
    while (!st.empty())
    {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl << endl;

    // set 출력
    cout << "[set] 중복을 제외한 학생 명단" << endl;
    for (auto name : s)
    {
        cout << name << " ";
    }
    cout << endl << endl;

    // map 출력
    cout << "[map] 학생별 신청 횟수" << endl;
    for (auto student : m)
    {
        cout << student.first << " : "
             << student.second << endl;
    }

    return 0;
}