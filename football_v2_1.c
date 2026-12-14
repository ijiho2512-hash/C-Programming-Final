#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#pragma execution_character_set("utf-8")
#endif

#define COUNT 5
#define MAX_QUESTIONS 30
#define NAME_SIZE 100

/* 한 줄을 읽고, 너무 긴 입력은 버린다. */
int readLine(char text[], int size) {
    int ch;
    char *newline;
    if (fgets(text, size, stdin) == NULL) return 0;
    newline = strchr(text, '\n');
    if (newline != NULL) {
        *newline = '\0';
        return 1;
    }
    if (feof(stdin)) return 1;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    text[0] = '\0';
    return 1;
}

/* 지정된 범위의 정수만 허용한다. EOF이면 -1을 반환한다. */
int readChoice(int min, int max) {
    char line[100], extra;
    int value;
    while (1) {
        printf("선택: ");
        if (!readLine(line, sizeof(line))) return -1;
        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) return value;
        printf("%d~%d 사이의 숫자를 입력하세요.\n", min, max);
    }
}

int readName(const char prompt[], char name[]) {
    while (1) {
        printf("%s", prompt);
        if (!readLine(name, NAME_SIZE)) return 0;
        if (name[strspn(name, " \t\r")] != '\0') return 1;
        printf("이름을 올바르게 입력하세요.\n");
    }
}

/* 분야별 질문과 설명 (같은 순서로 저장) */
const char *titles0[] = {
    "골 결정력",
    "슈팅 정확도",
    "슈팅 파워",
    "드리블",
    "볼 컨트롤",
    "패스 정확도",
    "기회 창출",
    "연계 플레이",
    "공간 침투",
    "공격 위치 선정",
    "신장(키)",
    "체격",
    "피지컬(몸싸움)",
    "최고 속도",
    "순간 가속력",
    "민첩성",
    "균형 감각",
    "점프력",
    "양발 활용",
    "공격 판단력",
};
const char *details0[] = {
    "좋은 득점 기회를 실제 골로 연결하는 능력입니다. 단순 득점 수보다 기회 대비 마무리 능력을 판단하세요.",
    "다양한 위치에서 원하는 방향으로 슈팅하는 능력입니다.",
    "공에 강한 힘을 실어 위협적인 슈팅을 만드는 능력입니다.",
    "공을 제어하면서 상대 수비수를 돌파하는 능력입니다.",
    "어려운 패스를 받아 다음 동작으로 연결하는 첫 터치 능력입니다.",
    "동료가 받기 좋은 위치로 정확히 공을 전달하는 능력입니다.",
    "동료나 자신에게 좋은 득점 기회를 만들어 주는 능력입니다.",
    "동료와 패스를 주고받으며 공격 흐름을 이어 가는 능력입니다.",
    "수비 뒤나 빈 공간으로 적절한 순간에 움직이는 능력입니다.",
    "득점이나 패스를 받기 유리한 위치를 잡는 능력입니다.",
    "헤더나 높은 공을 받는 상황에서 신장이 주는 공격상의 이점을 판단하세요.",
    "골격과 체중 등 체형이 공격 역할에 얼마나 유리한지 판단하세요.",
    "수비수와 접촉하면서 공을 지키거나 돌파하는 능력입니다.",
    "긴 거리에서 전력 질주할 때 도달하는 최대 속도입니다.",
    "짧은 거리에서 빠르게 속도를 높여 상대를 따돌리는 능력입니다.",
    "급격하게 방향을 바꾸며 수비를 피하는 능력입니다.",
    "접촉하거나 어려운 자세에서도 몸의 균형을 유지하는 능력입니다.",
    "공중볼을 향해 높이 뛰어오르는 능력입니다.",
    "주로 쓰는 발뿐 아니라 반대쪽 발로도 패스와 슈팅을 하는 능력입니다.",
    "슈팅, 패스, 돌파 중 상황에 맞는 선택을 내리는 능력입니다.",
};

const char *titles1[] = {
    "태클",
    "가로채기",
    "대인 방어",
    "수비 위치 선정",
    "공중볼 처리",
    "수비 커버",
    "압박 능력",
    "수비 판단력",
    "집중력",
    "수비 조율",
    "신장(키)",
    "체격",
    "피지컬(몸싸움)",
    "최고 속도",
    "순간 가속력",
    "민첩성",
    "점프력",
    "균형 감각",
    "체력",
    "볼 배급",
};
const char *details1[] = {
    "반칙 없이 상대의 공을 빼앗거나 차단하는 능력입니다.",
    "상대 패스 경로를 예측하고 공을 차단하는 능력입니다.",
    "일대일 상황에서 상대의 돌파를 저지하는 능력입니다.",
    "위험한 공간과 공격 경로를 막기 좋은 위치를 잡는 능력입니다.",
    "높은 공의 낙하 지점을 판단해 안전하게 처리하는 능력입니다.",
    "동료가 놓친 공간이나 상대 선수를 대신 막는 능력입니다.",
    "상대가 자유롭게 공을 다루지 못하도록 압박하는 능력입니다.",
    "태클할지 기다릴지 등 상황에 알맞게 판단하는 능력입니다.",
    "경기 내내 상대 움직임과 위험 상황을 놓치지 않는 능력입니다.",
    "동료와 소통하며 수비 간격과 조직을 유지하는 능력입니다.",
    "높은 공과 헤더를 방어할 때 신장이 주는 이점을 판단하세요.",
    "골격과 체중 등 체형이 수비 역할에 주는 이점을 판단하세요.",
    "상대와의 신체 접촉에서 밀리지 않고 공을 지키거나 빼앗는 능력입니다.",
    "빠른 공격수를 긴 거리에서 따라잡는 데 필요한 최대 속도입니다.",
    "상대의 갑작스러운 출발에 빠르게 대응하는 능력입니다.",
    "상대 방향 전환에 맞춰 빠르게 몸을 움직이는 능력입니다.",
    "공중볼 경합에서 높이 뛰어오르는 능력입니다.",
    "접촉 상황에서도 자세를 유지하며 수비하는 능력입니다.",
    "경기 후반에도 수비 활동량과 움직임을 유지하는 능력입니다.",
    "공을 빼앗은 후 안정적으로 동료에게 전달하는 능력입니다.",
};

const char *titles2[] = {
    "선방 능력",
    "반사 신경",
    "일대일 방어",
    "캐칭",
    "펀칭",
    "공중볼 판단",
    "위치 선정",
    "발밑 기술",
    "패스 및 빌드업",
    "킥 능력",
    "신장(키)",
    "체격",
    "리치",
    "피지컬(몸싸움)",
    "점프력",
    "민첩성",
    "유연성",
    "수비 조율",
    "판단력",
    "페널티킥 방어",
};
const char *details2[] = {
    "다양한 슈팅을 막아 실점을 방지하는 능력입니다.",
    "갑작스러운 슈팅이나 굴절에 빠르게 반응하는 능력입니다.",
    "공격수와 단독으로 맞서는 상황에서 슈팅 각도를 줄이고 막는 능력입니다.",
    "공을 흘리지 않고 안정적으로 잡는 능력입니다.",
    "잡기 어려운 공을 안전한 방향으로 쳐내는 능력입니다.",
    "크로스나 높은 공의 궤적을 읽고 적절히 처리하는 능력입니다.",
    "슈팅 각도와 공 위치에 맞추어 적절한 위치를 잡는 능력입니다.",
    "발로 공을 안정적으로 제어하고 압박을 벗어나는 능력입니다.",
    "정확한 패스로 팀의 공격 전개를 시작하는 능력입니다.",
    "긴 거리로 공을 정확하게 보내는 능력입니다.",
    "높은 슈팅과 크로스를 막는 데 신장이 주는 이점을 판단하세요.",
    "골격과 체중 등 체형이 골키퍼 역할에 주는 이점을 판단하세요.",
    "팔과 다리의 길이로 넓은 범위의 공을 처리하는 신체적 이점입니다.",
    "공중볼 처리 등 접촉 상황에서 몸을 안정적으로 유지하는 능력입니다.",
    "높은 공을 향해 뛰어오르는 능력입니다.",
    "빠르게 자세를 바꾸고 연속 동작을 수행하는 능력입니다.",
    "몸을 넓게 뻗거나 어려운 자세에서도 공을 막는 능력입니다.",
    "수비수에게 위치와 위험 상황을 전달하는 능력입니다.",
    "전진할지 골문을 지킬지 등 적절한 결정을 내리는 능력입니다.",
    "페널티킥 상황에서 방향과 타이밍을 판단해 막는 능력입니다.",
};

const char *titles3[] = {
    "골 결정력",
    "슈팅 정확도",
    "슈팅 파워",
    "드리블",
    "볼 컨트롤",
    "패스 정확도",
    "기회 창출",
    "연계 플레이",
    "태클",
    "가로채기",
    "대인 방어",
    "압박 능력",
    "신장(키)",
    "체격",
    "피지컬(몸싸움)",
    "최고 속도",
    "순간 가속력",
    "민첩성",
    "점프력",
    "균형 감각",
    "체력",
    "유연성",
    "양발 활용",
    "공격 위치 선정",
    "수비 위치 선정",
    "축구 지능",
    "전술 적응력",
    "일관성",
    "중요 경기 활약",
    "경기 영향력",
};
const char *details3[] = {
    "주어진 득점 기회를 골로 연결하는 능력입니다.",
    "원하는 방향으로 정확히 슈팅하는 능력입니다.",
    "강한 힘을 실어 슈팅하는 능력입니다.",
    "공을 제어하며 상대를 돌파하는 능력입니다.",
    "패스를 받고 공을 안정적으로 다루는 능력입니다.",
    "동료에게 정확하게 공을 전달하는 능력입니다.",
    "득점 가능성이 높은 상황을 만드는 능력입니다.",
    "동료와 협력해 공격 흐름을 이어 가는 능력입니다.",
    "반칙 없이 상대의 공을 빼앗는 능력입니다.",
    "상대 패스의 경로를 예측하고 차단하는 능력입니다.",
    "일대일 상황에서 상대의 돌파를 막는 능력입니다.",
    "상대의 시간과 공간을 줄이는 능력입니다.",
    "선수의 역할에서 키가 주는 실질적인 이점을 판단하세요.",
    "골격과 체중 등 체형이 경기 역할에 얼마나 유리한지 판단하세요.",
    "신체 접촉 상황에서 밀리지 않고 플레이하는 능력입니다.",
    "전력 질주 시 도달하는 최대 속도입니다.",
    "짧은 거리에서 빠르게 속도를 높이는 능력입니다.",
    "빠르게 방향을 전환하는 능력입니다.",
    "공중볼을 향해 높이 뛰어오르는 능력입니다.",
    "접촉이나 급격한 움직임에도 자세를 유지하는 능력입니다.",
    "경기 끝까지 활동량을 유지하는 능력입니다.",
    "다양한 자세에서도 자연스럽게 움직이는 능력입니다.",
    "양쪽 발을 효과적으로 사용하는 능력입니다.",
    "공격에 유리한 공간을 찾는 능력입니다.",
    "위험한 공간을 차단하기 좋은 위치를 잡는 능력입니다.",
    "경기 상황을 읽고 전술에 알맞게 판단하는 능력입니다.",
    "서로 다른 역할과 전술에 적응하는 능력입니다.",
    "여러 경기에서 안정적으로 경기력을 유지하는 능력입니다.",
    "부담이 큰 경기에서도 좋은 경기력을 보여주는 능력입니다.",
    "개인의 플레이가 팀 경기 흐름에 주는 긍정적 영향을 판단하세요.",
};

const char *titles4[] = {
    "규칙 준수",
    "상대 존중",
    "심판 존중",
    "팀원 존중",
    "감정 조절",
    "정직성",
    "안전 배려",
    "승패 수용",
    "책임감",
    "스포츠맨십",
};
const char *details4[] = {
    "고의적인 반칙이나 규칙 위반을 피하는 태도입니다.",
    "상대 선수를 비하하거나 위협하지 않고 존중하는 태도입니다.",
    "판정에 불만이 있더라도 모욕이나 위협 없이 대응하는 태도입니다.",
    "동료의 실수를 비난하기보다 존중하고 협력하는 태도입니다.",
    "도발이나 불리한 상황에서도 침착하게 행동하는 태도입니다.",
    "고의적인 다이빙이나 기만적인 행동을 피하는 태도입니다.",
    "상대가 다칠 수 있는 위험한 플레이를 피하는 태도입니다.",
    "승리와 패배 모두 겸손하고 성숙하게 받아들이는 태도입니다.",
    "자신의 실수와 행동에 책임을 지는 태도입니다.",
    "부상 선수에 대한 배려 등 경쟁을 넘어 스포츠 정신을 실천하는 태도입니다.",
};

const char *categories[] = {"공격 능력", "수비 능력", "골키퍼 능력", "종합 능력치", "경기 매너"};
const char **titles[] = {titles0, titles1, titles2, titles3, titles4};
const char **details[] = {details0, details1, details2, details3, details4};
int counts[] = {20, 20, 20, 30, 10};

/* 메뉴에서 분야 선택 */
int menu(void) {
    int i;
    printf("\n========================================\n");
    printf("           선수 비교 프로그램\n");
    printf("========================================\n");
    printf("\n비교할 능력치 부문을 선택해 주세요.\n\n");
    for (i = 0; i < COUNT; i++) printf("  %d. %s 비교 (%d문항)\n", i + 1, categories[i], counts[i]);
    printf("  0. 프로그램 종료\n\n");
    return readChoice(0, COUNT);
}

/* 응답은 1=A, 2=B, 3=동등, 4=판단하기 어려움 */
int compare(int category, const char a[], const char b[], int answers[]) {
    int i = 0, choice, count = counts[category];
    while (i < count) {
        printf("\n========================================\n");
        printf(" %s 비교 | QUESTION %02d / %02d\n", categories[category], i + 1, count);
        printf("========================================\n");
        printf("[%s]\n%s\n\n", titles[category][i], details[category][i]);
        printf("이 항목에서 더 우위인 선수는?\n");
        printf("  1. %s\n  2. %s\n  3. 동등\n  4. 판단하기 어려움 (평가 제외)\n", a, b);
        if (i > 0) printf("  0. 이전 질문\n");
        choice = readChoice(i > 0 ? 0 : 1, 4);
        if (choice == -1) return 0;
        if (choice == 0) { i--; continue; }
        answers[i] = choice;
        i++;
    }
    return 1;
}

/* 동일 배점: 승리 2단위, 동등 1단위씩, 제외 0단위.
   유효 응답만 사용하여 전체 점수를 100점으로 환산한다. */
void showResult(int category, const char a[], const char b[], int answers[]) {
    int i, winsA = 0, winsB = 0, ties = 0, skipped = 0;
    int unitsA, unitsB, total, scoreA, scoreB, filled;
    printf("\n================ 최종 비교 결과 ================\n");
    printf("%s | %s VS %s\n\n", categories[category], a, b);
    for (i = 0; i < counts[category]; i++) {
        printf("%02d. %s : ", i + 1, titles[category][i]);
        switch (answers[i]) {
        case 1: winsA++; printf("%s\n", a); break;
        case 2: winsB++; printf("%s\n", b); break;
        case 3: ties++; printf("동등\n"); break;
        case 4: skipped++; printf("평가 제외\n"); break;
        }
    }
    printf("\n우위 항목: %s %d개 / %s %d개\n", a, winsA, b, winsB);
    printf("동등: %d개 / 평가 제외: %d개\n", ties, skipped);
    unitsA = winsA * 2 + ties;
    unitsB = winsB * 2 + ties;
    total = unitsA + unitsB;
    if (total == 0) {
        printf("유효한 응답이 없어 점수와 승자를 산출할 수 없습니다.\n");
        return;
    }
    /* 0.01점 단위 정수 반올림, 두 점수의 합을 정확히 100으로 유지 */
    scoreA = (unitsA * 10000 + total / 2) / total;
    scoreB = 10000 - scoreA;
    printf("\n%s: %.2f점\n%s: %.2f점\n", a, scoreA / 100.0, b, scoreB / 100.0);
    filled = (scoreA * 40 + 5000) / 10000;
    printf("A [");
    for (i = 0; i < 40; i++) printf(i < filled ? "#" : "-");
    printf("] B\n");
    printf("점수 차이: %.2f점\n", (scoreA > scoreB ? scoreA - scoreB : scoreB - scoreA) / 100.0);
    if (unitsA > unitsB) printf("최종 우위 선수: %s\n", a);
    else if (unitsB > unitsA) printf("최종 우위 선수: %s\n", b);
    else printf("최종 결과: 동등\n");
    printf("※ 사용자 응답에 기반한 상대 평가입니다. 객관적 선수 순위는 아닙니다.\n");
}

int main(void) {
    char a[NAME_SIZE], b[NAME_SIZE];
    int category, action, answers[MAX_QUESTIONS], keepNames = 0;
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    while (1) {
        category = menu();
        if (category <= 0) break;
        if (!keepNames) {
            if (!readName("첫 번째 선수 이름: ", a)) break;
            do {
                if (!readName("두 번째 선수 이름: ", b)) return 0;
                if (strcmp(a, b) == 0) printf("서로 다른 선수 이름을 입력하세요.\n");
            } while (strcmp(a, b) == 0);
        }
        if (!compare(category - 1, a, b, answers)) break;
        showResult(category - 1, a, b, answers);
        printf("\n1. 같은 선수의 다른 분야 비교\n2. 새로운 선수 비교 (메인 화면)\n0. 종료\n");
        action = readChoice(0, 2);
        if (action <= 0) break;
        keepNames = (action == 1);
    }
    printf("\n프로그램을 종료합니다.\n");
    return 0;
}
