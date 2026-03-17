#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

enum Status
{
	HP,
	MP,
	ATK,
	DEF,
	STR,
	LUK,
	stat_count
};

void inputStat(vector<int>& stat, int idx1, int idx2, string name1, string name2, int minValue)
{
	while (true)
	{
		cout << name1 << "(와/과) " << name2 << "를 입력해주세요 : ";
		cin >> stat[idx1] >> stat[idx2];

		if (stat[idx1] <= minValue || stat[idx2] <= minValue)
		{
			cout << name1 << " 또는 " << name2 << "의 값이 너무 작습니다. 다시 입력해주세요.\n";
		}
		else
		{
			break;
		}
	}
}

void ChargePotion(int* p_CHPPotion, int* p_CMPPotion) 
{	
	(*p_CHPPotion)++;
	(*p_CMPPotion++)++;
}

void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
	*p_HPPotion = count;
	*p_MPPotion = count;
}

void RandomStat(vector<int>& stat) {
	int LUKbonus = stat[LUK] / 10;
	int roll = rand() % (10 + LUKbonus);

	cout << "능력치 성장! (행운 보너스: +" << LUKbonus << ")" << endl;

	if (roll >= 7)
	{
		stat[ATK] += 10;
		stat[STR] += 5;
		cout << "1티어급!! 공격력 +10, 힘 +5" << endl;
	}
	else if (roll >= 4)
	{
		stat[HP] += 30;
		stat[MP] += 30;
		cout << "2티어급! HP +30, MP +30" << endl;
	}
	else
	{
		stat[DEF] += 5;
		stat[LUK] += 2;
		cout << "3티어급... 방어력 +5, 행운 +2" << endl;
	}
}

int main(void) 
{	
	srand((unsigned int)time(NULL));
	int lev = 1;
	vector<int>stat(stat_count, 0);

	inputStat(stat, HP, MP, "HP", "MP", 50);
	inputStat(stat, ATK, DEF, "공격력", "방어력", 0);
	stat[STR] = 10;
	stat[LUK] = 10;
	int StrATK = 0;

	int HPPotion = 0;
	int MPPotion = 0;
	setPotion(8, &HPPotion, &MPPotion);
	cout << "<포션이 지급되었습니다> 지급된 포션의 수 ==> HP포션 : " << HPPotion << ", MP포션 : " << MPPotion << endl;
	
	int user_input = 0;
	while (true)
	{
		cout << "<=====================================선택지=====================================>" << endl;
		cout << "1.HP UP / 2.MP UP / 3.공격력 UP / 4.방어력 UP / 5.현재 능력치 / 6.Level Up / 0.나가기" << endl;
		cout << "선택지를 골라주세요: ";
		cin >> user_input;

		switch (user_input)
		{
		case 1:
			if (HPPotion <= 0)
			{
				cout << "포션이 부족합니다.";
			}
			else
			{
				stat[HP] += 20;
				HPPotion--;
				cout << "HP포션을 사용하여 HP가 20회복되었습니다. 포션이 1개 차감됩니다.\n";
				cout << "현재 HP: " << stat[HP] << "\n";
				cout << "남은 포션 수: " << HPPotion << "\n";
			}
			break;
		case 2:
			if (MPPotion <= 0)
			{
				cout << "포션이 부족합니다.\n";
			}
			else
			{
				stat[MP] += 20;
				MPPotion--;
				cout << "MP포션을 사용하여 MP가 20회복되었습니다. 포션이 1개 차감됩니다.\n";
				cout << "현재 MP: " << stat[MP] << "\n";
				cout << "남은 포션 수: " << MPPotion << "\n";
			}
			break;
		case 3:
			stat[ATK] *= 2;
			StrATK = stat[ATK] + stat[ATK] * stat[STR] / 100.0;
			cout << "<<공격력 2배상승!>>" << endl;
			cout << "현재 공격력 : " << stat[ATK] << " ==> STR보정후 : " << StrATK << endl;
			break;
		case 4:
			stat[DEF] *= 2;
			cout << "<<방어력 2배상승!>>" << endl;
			cout << "현재 방어력 : " << stat[DEF] << endl;
			break;
		case 5:
			StrATK = stat[ATK] + stat[ATK] * stat[STR] / 100.0;
			cout << "<======현재 능력치======>" << endl;
			cout << "HP : " << stat[HP] << endl
				<< "MP : " << stat[MP] << endl
				<< "공격력 : " << stat[ATK] << " ==> STR보정후 : " << StrATK << endl
				<< "방어력 : " << stat[DEF] << endl
				<< "현재 레벨 : " << lev << endl
				<< "현재 포션의 개수 ==> HP포션 : " << HPPotion << " MP포션 : " << MPPotion << endl
				<< "힘(STR): " << stat[STR] << endl
				<< "행운(LUK): " << stat[LUK] << endl;
			break;
		case 6:
			lev++;
			ChargePotion(&HPPotion, &MPPotion);
			cout << "레벨업! HP/MP 포션이 지급됩니다." << endl;
			cout << "현재 레벨 : " << lev << endl;
			cout << "현재 포션의 개수 ==> HP포션 : " << HPPotion << " MP포션 : " << MPPotion << endl;
			RandomStat(stat);
			break;
		case 0:
			cout << "게임을 종료합니다." << endl;
			return 0;
		default:
			cout << "잘못된 입력입니다." << endl;
			break;
		}
	}

	return 0;
}