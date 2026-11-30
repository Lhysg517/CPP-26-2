
#include <iostream>
#include <string>
#include <vector>
#include <fstream>      // 14주차: 파일 입출력
#include <stdexcept>    // 14주차: 예외처리
#include "./user.h"
using namespace std;

const int mapX = 5;
const int mapY = 5;

// 캐릭터별 게임 상태
struct PlayerState
{
    int x = 0;
    int y = 0;
    bool hasWeapon = false;
    bool hasArmor = false;
    bool finished = false;
};

// 함수 선언
bool checkXY(int user_x, int mapX, int user_y, int mapY);
void displayMap(const vector<vector<int>>& map, int user_x, int user_y);
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y);
bool CheckUser(const User& user);

void checkState(const vector<vector<int>>& map, int user_x, int user_y,
                User& user, bool& hasWeapon, bool& hasArmor);

// 14주차 추가: 맵 파일 읽기 함수 선언
void loadMap(vector<vector<int>>& map);

int main()
{
    // 14주차 변경: 2차원 벡터 초기화
    vector<vector<int>> map(mapY, vector<int>(mapX, 0));

    // 14주차 추가: 파일 읽기 및 예외처리
    try
    {
        loadMap(map);
    }
    catch (const exception& e)
    {
        cerr << "오류 발생: " << e.what() << endl;
        return 1;
    }

    // 두 캐릭터 생성
    Magician magician;
    Warrior warrior;

    // 부모 클래스 포인터로 관리
    User* users[2] = { &magician, &warrior };

    string names[2] = { "Magician", "Warrior" };

    // 캐릭터별 상태
    PlayerState states[2];

    int turn = 0;

    cout << "MUD 게임을 시작합니다." << endl;
    cout << "Magician과 Warrior가 번갈아 게임을 진행합니다." << endl;

    while (true)
    {
        // 두 캐릭터 모두 종료되면 게임 종료
        if (states[0].finished && states[1].finished)
        {
            cout << "모든 캐릭터의 게임이 종료되었습니다." << endl;
            break;
        }

        int current = turn % 2;
        turn++;

        // 종료된 캐릭터는 건너뛰기
        if (states[current].finished)
        {
            continue;
        }

        User& user = *users[current];
        PlayerState& state = states[current];

        cout << endl;
        cout << "========== " << names[current]
             << " 차례 ==========" << endl;

        cout << "현재 HP: " << user.GetHP() << endl;
        cout << "현재 위치: (" << state.x
             << ", " << state.y << ")" << endl;

        cout << "무기: ";

        if (state.hasWeapon)
        {
            cout << "보유";
        }
        else
        {
            cout << "없음";
        }

        cout << " / 갑옷: ";

        if (state.hasArmor)
        {
            cout << "보유";
        }
        else
        {
            cout << "없음";
        }

        cout << endl;

        cout << "명령어를 입력하세요 "
             << "(상,하,좌,우,지도,정보,종료): ";

        string user_input;

        if (!(cin >> user_input))
        {
            cout << "입력이 종료되어 게임을 종료합니다." << endl;
            break;
        }

        // 이동할 좌표
        int next_x = state.x;
        int next_y = state.y;

        // 명령어 처리
        if (user_input == "상")
        {
            next_y -= 1;
        }
        else if (user_input == "하")
        {
            next_y += 1;
        }
        else if (user_input == "좌")
        {
            next_x -= 1;
        }
        else if (user_input == "우")
        {
            next_x += 1;
        }
        else if (user_input == "지도")
        {
            displayMap(map, state.x, state.y);
            continue;
        }
        else if (user_input == "정보")
        {
            cout << names[current] << ": "
                 << user << endl;
            continue;
        }
        else if (user_input == "종료")
        {
            cout << names[current]
                 << "의 게임을 종료합니다." << endl;

            state.finished = true;
            continue;
        }
        else
        {
            cout << "잘못된 입력입니다. 다시 입력하세요." << endl;
            continue;
        }

        // 지도 밖 이동 확인
        bool inMap = checkXY(next_x, mapX, next_y, mapY);

        if (inMap == false)
        {
            cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
            continue;
        }

        // 정상 이동
        state.x = next_x;
        state.y = next_y;

        cout << "이동했습니다. ";
        cout << "현재 위치: (" << state.x
             << ", " << state.y << ")" << endl;

        // 이동할 때마다 HP 1 감소
        user.DecreaseHP(1);

        // 이동으로 HP가 0이 된 경우
        if (CheckUser(user) == false)
        {
            displayMap(map, state.x, state.y);

            cout << names[current]
                 << "의 HP가 0 이하가 되었습니다." << endl;
            cout << "실패했습니다." << endl;

            state.finished = true;
            continue;
        }

        // 아이템, 적, 포션 확인
        checkState(map, state.x, state.y,
                   user, state.hasWeapon, state.hasArmor);

        // 이동 후 지도 출력
        displayMap(map, state.x, state.y);

        // HP 확인
        if (CheckUser(user) == false)
        {
            cout << names[current]
                 << "의 HP가 0 이하가 되었습니다." << endl;
            cout << "실패했습니다." << endl;

            state.finished = true;
            continue;
        }

        // 목적지 도착 여부 확인
        bool finish = checkGoal(map, state.x, state.y);

        if (finish == true)
        {
            cout << names[current]
                 << "이(가) 목적지에 도착했습니다!" << endl;
            cout << "성공! 축하합니다!" << endl;

            state.finished = true;
        }
    }

    return 0;
}


// 지도 출력 함수
void displayMap(const vector<vector<int>>& map, int user_x, int user_y)
{
    cout << endl;
    cout << "========== 전체 지도 ==========" << endl;

    for (int i = 0; i < mapY; i++)
    {
        for (int j = 0; j < mapX; j++)
        {
            if (i == user_y && j == user_x)
            {
                cout << " USER |";
            }
            else
            {
                int posState = map[i][j];

                switch (posState)
                {
                case 0:
                    cout << "      |";
                    break;

                case 1:
                    cout << "아이템|";
                    break;

                case 2:
                    cout << "  적  |";
                    break;

                case 3:
                    cout << " 포션 |";
                    break;

                case 4:
                    cout << "목적지|";
                    break;

                default:
                    cout << "      |";
                    break;
                }
            }
        }

        cout << endl;
        cout << " -------------------------------- " << endl;
    }
}


// 지도 범위 확인 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY)
{
    bool checkFlag = false;

    if (user_x >= 0 && user_x < mapX &&
        user_y >= 0 && user_y < mapY)
    {
        checkFlag = true;
    }

    return checkFlag;
}


// 목적지 확인 함수
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y)
{
    if (map[user_y][user_x] == 4)
    {
        return true;
    }

    return false;
}


// HP 확인 함수
bool CheckUser(const User& user)
{
    if (user.GetHP() > 0)
    {
        return true;
    }

    return false;
}


// 아이템, 적, 포션 확인 함수
void checkState(const vector<vector<int>>& map, int user_x, int user_y,
                User& user, bool& hasWeapon, bool& hasArmor)
{
    int posState = map[user_y][user_x];

    switch (posState)
    {
    case 0:
        // 빈 공간
        break;

    case 1:
        // 아이템 위치 방문 시 개수 증가
        user.IncreaseItemCnt(1);

        // 무기
        if (user_x == 1 && user_y == 0)
        {
            cout << "무기가 있습니다." << endl;

            if (hasWeapon == false)
            {
                hasWeapon = true;
                cout << "무기를 획득했습니다!" << endl;
                cout << "이제 적을 만나면 처치할 수 있습니다." << endl;
            }
            else
            {
                cout << "이미 무기를 보유하고 있습니다." << endl;
            }
        }

        // 갑옷
        else if (user_x == 0 && user_y == 1)
        {
            cout << "갑옷이 있습니다." << endl;

            if (hasArmor == false)
            {
                hasArmor = true;
                cout << "갑옷을 획득했습니다!" << endl;
                cout << "적에게 받는 피해가 감소합니다." << endl;
            }
            else
            {
                cout << "이미 갑옷을 보유하고 있습니다." << endl;
            }
        }

        break;

    case 2:
        cout << "적이 있습니다." << endl;

        // 캐릭터별 공격 함수 호출
        user.doAttack();

        // 무기를 보유한 경우
        if (hasWeapon == true)
        {
            cout << "무기를 사용하여 적을 처치했습니다!" << endl;
            cout << "적에게 추가 피해를 받지 않았습니다." << endl;
        }
        else if (hasArmor == true)
        {
            user.DecreaseHP(1);

            cout << "갑옷으로 적의 공격을 방어했습니다." << endl;
            cout << "HP가 1 감소했습니다." << endl;
        }
        else
        {
            user.DecreaseHP(2);

            cout << "적에게 공격받았습니다." << endl;
            cout << "HP가 2 감소했습니다." << endl;
        }

        break;

    case 3:
        cout << "포션이 있습니다." << endl;

        user.IncreaseHP(2);

        cout << "포션을 사용하여 HP가 2 증가했습니다." << endl;
        break;

    case 4:
        // 목적지는 checkGoal()에서 처리
        break;

    default:
        break;
    }
}


// 14주차 추가: map.txt 파일을 읽는 함수
void loadMap(vector<vector<int>>& map)
{
    ifstream is{"map.txt"};

    // 예외처리 1: 파일 열기 실패
    if (!is)
    {
        throw runtime_error("map.txt 파일을 열 수 없습니다.");
    }

    // 파일에서 맵 데이터 읽기
    for (int i = 0; i < mapY; i++)
    {
        for (int j = 0; j < mapX; j++)
        {
            // 예외처리 2: 데이터 읽기 실패
            if (!(is >> map[i][j]))
            {
                throw runtime_error("맵 데이터가 올바르지 않습니다.");
            }

            // 예외처리 3: 잘못된 맵 숫자
            if (map[i][j] < 0 || map[i][j] > 4)
            {
                throw runtime_error("잘못된 맵 숫자가 입력되었습니다.");
            }
        }
    }

    is.close();

    cout << "맵 파일을 성공적으로 불러왔습니다." << endl;
}
