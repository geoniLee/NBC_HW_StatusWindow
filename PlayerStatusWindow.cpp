#include<iostream>
#include <vector>

using namespace std;

// 포션 초기값
void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {
    *p_HPPotion = count;
    *p_MPPotion = count;
}

// 포션 사용
void usePotion(int* p_Potion, int* target, string name) {
    if (*p_Potion <= 0) {
        cout << "보유한 포션이 부족합니다.\n";
        return;
    }

    *p_Potion -= 1;
    *target += 20;

    cout << name << "포션을 사용합니다.(" << name << " + 20) " << name << " 포션이 1개 차감됩니다.\n";
    cout << "현재 " << name << ": " << *target << "\n";
    cout << "남은 " << name << "포션 수: " << *p_Potion << "\n";
}

// 스탯 증가
void incStat(int* target, string name) {
    *target *= 2;

    cout << "* " << name << "이 2배로 증가하였습니다.\n";
    cout << "현재" << name << ": " << *target << "\n";
}

//레벨 업
void levelUp(int* level, int* HPPotion, int* MPPotion) {
    *level += 1;
    *HPPotion += 1;
    *MPPotion += 1;

    cout << "* 레벨업! HP/MP 포션이 지급됩니다.\n";
    cout << "남은 HP/MP 포션 수 : " << *HPPotion << "/" << *MPPotion << "\n";
}

int main() {
    vector<int> playerStat(7, 0);
    vector<string> playerStatText = { "레벨", "HP", "MP", "공격력","방어력","힘", "민첩" };
    int idx = 1;

    // Init(스탯)
    playerStat[0] = 1;
    while (idx < 6) {
        cout << playerStatText[idx] << "와 " << playerStatText[idx + 1] << "을/를 입력해 주세요: ";
        cin >> playerStat[idx] >> playerStat[idx + 1];
        if (idx < 2 && (playerStat[idx] <= 50 || playerStat[idx + 1] <= 50)) {
            cout << playerStatText[idx] << "나" << playerStatText[idx + 1] << "의 값이 너무 작습니다.\n";
        }
        else if (idx < 6 && (playerStat[idx] <= 0 || playerStat[idx + 1] <= 0)) {
            cout << playerStatText[idx] << "나" << playerStatText[idx + 1] << "의 값이 너무 작습니다.\n";
        }
        else {
            idx += 2;
        }
    }

    // Init(아이템)
    int p_HPPotion, p_MPPotion;
    setPotion(5, &p_HPPotion, &p_MPPotion);
    cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)\n";

    cout << "=============================================\n";
    cout << "<스탯 관리 시스템>\n";
    cout << "1.HP UP \n2.MP UP \n3.공격력 UP \n4.방어력 UP \n5.현재 능력치 \n6.Level Up \n7.힘 UP \n8. 민첩 UP\n0.나가기\n";
    while (1) {
        int command;
        cout << "번호를 선택해 주세요: ";
        cin >> command;

        switch (command)
        {
        case 0:
            cout << "프로그램을 종료합니다.";
            return 0;
        case 1:
            usePotion(&p_HPPotion, &playerStat[1], playerStatText[1]);
            break;
        case 2:
            usePotion(&p_MPPotion, &playerStat[2], playerStatText[2]);
            break;
        case 3:
            incStat(&playerStat[3], playerStatText[3]);
            break;
        case 4:
            incStat(&playerStat[4], playerStatText[4]);
            break;
        case 5:
            cout << "* ";
            for (int i = 0; i < playerStat.size(); ++i) {
                cout << playerStatText[i] << " : " << playerStat[i];
                if (i != playerStat.size() - 1) cout << ", ";
            }
            cout << "\n";
            cout << "남은 HP/MP 포션 수 : " << p_HPPotion << "/" << p_MPPotion << "\n";
            break;
        case 6:
            levelUp(&playerStat[0], &p_HPPotion, &p_MPPotion);
            break;
        case 7:
            incStat(&playerStat[5], playerStatText[5]);
            break;
        case 8:
            incStat(&playerStat[6], playerStatText[6]);
            break;
        default:
            cout << "유효하지 않은 값입니다.\n";
            break;
        }
    }
}
