#pragma warning(disable: 4996) // scanf() 오류처럼, PlaySound() 함수 사용 시에 생기는 오류를 무시합니다.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>
#include <string.h>
#include <mmsystem.h> // 배경음악 재생에 필요한 모듈입니다.
#pragma comment(lib, "winmm.lib") // 이하 동일

#define START_LIFE_POINT 3
#define TIME_LIMIT 3 // 다음 단어가 새로 나올 때까지 걸리는 시간입니다

#define BASE_X 50 // UI의 기본 x값입니다
#define GROUND_POS 20 // 땅의 위치 (숫자를 높이면 땅이 내려가고, 숫자를 낮추면 땅이 올라갑니다)

#define MAX_USERS 5 //리더 보드에 표시 가능한 최대 유저 수 (만약 5라면 최대 5등까지만 리더보드에 존재)

#define DROP_TIME 500 // 단어가 내려가기까지 걸리는 시간입니다 (단위: ms | ex. 500ms = 0.5s)
#define FAST_DROP_TIME 250 // (일반보다 2배 정도 더 빠른 속도)

#define NEXT_REQUIREMENT 10 // 다음 스테이지까지 필요한 단어 수입니다

#define EASY_LETTERS 5
#define MEDIUM_LETTERS 6
#define HARD_LETTERS 7
// 쉬움, 보통, 어려움 난이도에서 단어들의 글자 수를 나타냅니다

#define MAX_WORDS 10 // 화면에 나타날 수 있는 단어 수의 최댓값입니다
#define MIN_X 25
#define MAX_X 90
// MIN_X는 단어가 생성될 수 있는 최소 x값, MAX_X는 단어가 생성될 수 있는 최대 x값입니다 (25 ~ 90의 x값에서 단어가 생성됩니다)
#define BGMPATH "Acidrain.wav"
#define BGM2PATH "Gameover.wav"
#define STARTSOUNDPATH "coin1.wav"
#define SELSOUNDPATH "coin6.wav" // 0525 백주하 - 배경음악과 효과음의 경로(파일명)입니다.
#define LVUPSOUNDPATH "levelup.wav"
#define SCRIPTSOUNDPATH "scriptsound.wav"

struct user_info {
char name[10];
int score;
};

struct Word {
char text[10];
int x;
int y;
int alive;
int fast_drop;
int bonus; // 0525 백주하 - bonus의 상태가 1이면 단어가 빨간색이고, 단어를 성공적으로 입력했을 떄 생명바가 하나 추가됩니다.
};
// 구조체 설명: text는 단어(문자열)입니다, x와 y는 단어의 위치를 나타냅니다, alive는 단어가 아직 화면에 나타나 있는지를 나타냅니다 (있다면 1, 없으면 0)
// fast_drop은 이 단어가 빨리 떨어지는 애인지 아닌지를 나타냅니다 (빠르면 1, 일반이면 0)

const char* size_5_words[] = {
"brave", "grace", "sweet", "flame", "proud", "shine", "clean", "trust", "might", "liver",
"heart", "bride", "plane", "stone", "glory", "quiet", "brisk", "sugar", "noble", "crown",
"trust", "ocean", "storm", "happy", "frank", "dress", "solid", "clock", "smile", "green",
"sound", "light", "truth", "think", "noble", "grand", "peace", "clear", "dream", "shine",
"apple", "stern", "plant", "blaze", "stone", "bread", "music", "swept", "cloud", "sight",
"sword", "choir", "trend", "pluck", "bride", "crisp", "faith", "smart", "guard", "glare",
"kneel", "nurse", "latch", "fresh", "match", "moral", "pride", "grace", "quest", "speed",
"reach", "cover", "serve", "light", "tears", "crime", "vital", "range", "woven", "vivid",
"adore", "spoil", "blend", "river", "chase", "worth", "dwell", "trend", "elope", "steel",
"fancy", "brush", "glide", "bloom", "hover", "stage", "issue", "woven", "jolly", "twist"
};
const char* size_6_words[] = {
"thrive", "puzzle", "nature", "listen", "honest", "ribbon", "gather", "circle", "beauty", "candle",
"wonder", "silver", "journy", "button", "desire", "timber", "little", "glance", "strong", "fruity",
"subtle", "burden", "kindly", "drawer", "banner", "frozen", "gloomy", "hazard", "forgot", "jungle",
"breeze", "lumber", "poetry", "modern", "choice", "notice", "figure", "orange", "manner", "plague",
"unlock", "quartz", "unfair", "rocket", "vision", "bottle", "temple", "spirit", "urgent", "winter",
"velvet", "castle", "wander", "famous", "anchor", "future", "battle", "random", "charge", "fierce",
"damage", "humble", "embody", "gentle", "fabric", "bright", "gather", "legend", "humour", "circle",
"injure", "market", "jester", "accept", "kitten", "reward", "lament", "candle", "magnet", "though",
"narrow", "rescue", "object", "tender", "parade", "blazer", "quiver", "weight", "refine", "wisdom",
"signal", "silent", "tunnel", "dignity", "urgent", "moment", "vacuum", "submit", "wander", "gather"
};

const char* size_7_words[] = {
"balance", "journey", "fortune", "picture", "mystery", "remains", "capture", "diamond", "compass", "freedom",
"counter", "glimmer", "freedom", "harvest", "justice", "inspect", "natural", "journal", "quality", "kitchen",
"rescuee", "landing", "trusted", "machine", "village", "notable", "wealthy", "opinion", "without", "passion",
"amounty", "quickly", "ancient", "respect", "charity", "satisfy", "compete", "teacher", "courage", "uncover",
"delight", "venture", "destiny", "waiting", "embrace", "zealous", "fantasy", "ability", "fashion", "balance",
"flutter", "glorify", "defense", "graceful", "elastic", "harvest", "fiction", "honesty", "gesture", "insight",
"harmony", "kindred", "impress", "kingdom", "justice", "leading", "knowing", "liberty", "landing", "lovable",
"meaning", "measure", "network", "moments", "officer", "mystics", "patient", "notable", "quickly", "opinion",
"release", "patience", "spirit", "process", "trusted", "purpose", "upgrade", "reflect", "vintage", "refined",
"warrior", "refrain", "zealots", "respect", "academy", "science", "believe", "shelter", "clarity", "sincere"
};

void hidecursor(int yes);
void gotoxy(int x, int y);

void leaderboard_menu(struct user_info* users);
void difficulty_menu(int diff);

void clear_word(int x, int y, int size);
void add_word(struct Word* word_list, int size);
void update_words(struct Word* word_list, int size, int speed, int* life_point, int* maingame_running);
int check_input(char* input, struct Word* word_list, int size, int* life_point);

void show_life(int life_point);
void down_life_point(int* life_point, int* running);

void leaderboard_register(struct user_info* users, int block_cnt, int i);
int check_record(struct user_info* users, int block_cnt);
void show_ending(int minute, int second, int block_cnt, int* maingame_running, int* is_replay, int diff, struct user_info* users);
void ending_menu(int chosen, int diff, int is_newrecord);

void level_up(int* diff, int* block_cnt, int* running, int* is_replay, int* maingame_running, struct Word* word_list, int* size, int* recording_time);
void make_dict_words(char arr[], int size);
void intro(int* running);

// system("cls");를 사용하니 화면 깜빡임이 심해서 사용하지 않았습니다 (그래서 코드가 조금 복잡해졌습니다, 죄송합니다)

int main(void) {
srand(time(0));
int running = 2, maingame_running = 1, is_replay = 0, skip = 0; //running은 프로그램 자체, maingame_running은 메인 게임, is_replay는 게임을 재시작하는 경우인지 판단
int block_cnt;
char ch, input[10];
int size = 6, diff = 1, time_left = TIME_LIMIT, j = 0, minute = 0, second = 0;
struct user_info users[MAX_USERS] = { 0 };

intro(&running);

while (running == 1) {
hidecursor(1);
// 난이도 고르기
if (!is_replay) {
difficulty_menu(diff);
PlaySound(TEXT(STARTSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC); // 0525 백주하 - 시작 시 효과음입니다.

while (1) {
if (_kbhit()) {
ch = _getch();
if (ch == '1' || ch == '2' || ch == '3' || ch == '4') {
diff = ch - '0';
difficulty_menu(diff);
}
else if (ch == '\r') {
maingame_running = 1;
break;
}
else if (ch == 27) {
running = 0;
break;
}
}
}

if (!running) {
system("cls");
break;
}

system("cls");
Sleep(1000);
}

switch (diff) {
case 1:
size = EASY_LETTERS + 1;
break;
case 2:
size = MEDIUM_LETTERS + 1;
break;
case 3:
size = HARD_LETTERS + 1;
break;
case 4:
leaderboard_menu(users);
maingame_running = 0;
skip = 1;
break;
}

int s_time = time(0), last_drop_time1 = clock(), last_drop_time2 = clock();
int recording_time = time(0); // 송석현추가 종료화면에 나올 제거된 문자열 블럭수와 게임이 돌아간 시간을 기록하기 위한 변수입니다.
int life_point = START_LIFE_POINT; // 송석현추가 0524 - 목숨이 얼마인지를 저장합니다.
struct Word word_list[MAX_WORDS] = { 0 };
is_replay = 0;
block_cnt = 0;
// 게임 화면

if (!skip) {
PlaySound(TEXT(BGMPATH), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
gotoxy(0, 1);
printf("Esc 눌러서 나가기------------------------------------------------------------------------------------------------------"); //천장
gotoxy(0, GROUND_POS);
printf("-----------------------------------------------------------------------------------------------------------------------"); //땅

for (int i = 0; i < MAX_WORDS; i++) {
word_list[i].alive = 0;
clear_word(word_list[i].x, word_list[i].y, size);
}
add_word(word_list, size);

}
skip = 0;

while (maingame_running) {
time_left = TIME_LIMIT - (time(0) - s_time);
time_t now = time(0);
int elapsed = (int)(now - recording_time);

minute = elapsed / 60;
second = elapsed % 60;

hidecursor(1);
gotoxy(BASE_X - 21, 0);
printf("생존 시간: %02d:%02d\t다음 단어까지: 00:%02d\t제거된 블럭: %d", minute, second, time_left, block_cnt);

gotoxy(BASE_X + 40, 0);
printf("LIFE "); // 기존 출력 지우기용 공백
gotoxy(BASE_X + 40, 0);
show_life(life_point);
//송석현 추가 - 배터리 상태를 출력함

if (time(0) - s_time >= TIME_LIMIT) { // 다음 단어를 생성할 시간이 됐다면
s_time = time(0);
add_word(word_list, size);
}

for (int i = 0; i < MAX_WORDS; i++) {
if (!(word_list[i].fast_drop)) {

if ((clock() - last_drop_time1) >= DROP_TIME) { // 단어를 밑으로 내릴 시간이 됐다면 (일반)
update_words(word_list, size, 0, &life_point, &maingame_running);
last_drop_time1 = clock();
}

}
else {
if ((clock() - last_drop_time2) >= FAST_DROP_TIME) { // 단어를 밑으로 내릴 시간이 됐다면 (FAST_DROP_TIME)
update_words(word_list, size, 1, &life_point, &maingame_running);
last_drop_time2 = clock();
}
}
}

// 입력창 구현

// gotoxy() 함수 때문에 입력칸이 특정되어서 강의에서 나온대로 할 수 없었습니다

gotoxy(BASE_X + 4, GROUND_POS + 2); // 그래서 입력칸으로 이동 뒤
for (int k = 0; k < j; k++) { // 지금까지 input에 저장되었던 글자 출력 후
printf("%c", input[k]);
}
for (int l = j; l < size - 1; l++) { // 아직 입력되지 않은 부분은 공백으로 출력하게 한 뒤
printf(" ");
}
gotoxy(BASE_X + 4 + j, GROUND_POS + 2); // 사용자가 입력을 시작하는 칸으로 이동하게 해서 구현했습니다
hidecursor(0);

if (_kbhit()) {
ch = _getch();

if (ch == 27) { // Esc를 누르면 프로그램 종료가 아니라 다시 난이도 설정으로 돌아가다록 했습니다
break;
}

else if (ch == 8 && j > 0) { // 백스페이스를 누르면 글자 지우기 기능
j--;
input[j] = '\0';
}

else if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
if (j < size - 1) {
input[j] = ch;
j++;
}
}
}

if (j >= size - 1) { // 사용자가 5글자를 모두 입력한 상태라면
input[size - 1] = '\0';
gotoxy(BASE_X + 4, GROUND_POS + 2);
printf("%s", input); // 입력한 최종 글자를 출력
int matched = check_input(input, word_list, size, &life_point);
if (matched) {
block_cnt++;
if (diff < 3) {
level_up(&diff, &block_cnt, &running, &is_replay, &maingame_running, word_list, &size, &recording_time);
switch (diff) {
case 1:
size = EASY_LETTERS + 1;
break;
case 2:
size = MEDIUM_LETTERS + 1;
break;
case 3:
size = HARD_LETTERS + 1;
break;
}
}
}

j = 0;
}

Sleep(10); //너무 빠른 반복을 막기 위해 0.01초 정도 기다리게 했습니다
}
system("cls");
gotoxy(0, 0);
if (life_point == 0)
show_ending(minute, second, block_cnt, &maingame_running, &is_replay, diff, users);
//continue_game
}
return 0;
}

void hidecursor(int yes) {
HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
CONSOLE_CURSOR_INFO cursorInfo;

GetConsoleCursorInfo(consoleHandle, &cursorInfo);
if (yes) cursorInfo.bVisible = FALSE;
else cursorInfo.bVisible = TRUE;
SetConsoleCursorInfo(consoleHandle, &cursorInfo);
}

void gotoxy(int x, int y) { // UI나 단어의 위치를 설정/변경하는 함수입니다
COORD Cur = { x, y };
SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Cur);
}

void leaderboard_menu(struct user_info* users) {
system("cls");
int staying = 1;
int start_x = 45;
int start_y = 4;

int record_found = 0;
gotoxy(start_x - 3, start_y - 2);
printf(" Esc 눌러서 나가기 ");
gotoxy(start_x - 31, start_y + 2);
printf("------------------------------ 제거한 블럭 수 순위 ------------------------------");
for (int i = 0; i < MAX_USERS; i++) {
if (users[i].name[0] != '\0') {
record_found = 1;
gotoxy(start_x - 2, start_y + i + 6);
printf("%d.\t%10s\t%d점", i + 1, users[i].name, users[i].score);
}
}
if (!record_found) {
gotoxy(start_x + 5, start_y + 7);
printf("순위 없음");
}

char ch;
while (1) {
if (_kbhit()) {
ch = _getch();
if (ch == 27) {
system("cls");
Sleep(1000);
break;
}
}
}

}

void difficulty_menu(int diff) {
int start_x = 45;
int start_y = 5;

system("cls");

for (int i = 1; i <= 4; i++) {
int box_y = start_y + (i - 1) * 3; // 박스의 크기가 3칸이라서 3을 곱해주었습니다

if (i == diff) {
PlaySound(TEXT(SELSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
gotoxy(start_x, box_y);
printf("ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ");
gotoxy(start_x, box_y + 1);
if (i == 1) {
printf("| 1. 쉬움 |");
PlaySound(TEXT(SELSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
}
if (i == 2) {
printf("| 2. 보통 |");
PlaySound(TEXT(SELSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
}
if (i == 3) {
printf("| 3. 어려움(무한 모드) |");
PlaySound(TEXT(SELSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
}
if (i == 4) {
printf("| 4. 리더 보드 |");
PlaySound(TEXT(SELSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
}

gotoxy(start_x, box_y + 2);
printf("ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ");
}
else {
gotoxy(start_x, box_y + 1);
if (i == 1) {
printf(" 1. 쉬움 ");
}
if (i == 2) {
printf(" 2. 보통 ");
}
if (i == 3) {
printf(" 3. 어려움(무한 모드) ");
}
if (i == 4) {
printf(" 4. 리더 보드 ");
}
}
}
gotoxy(start_x - 20, start_y + 15);
printf("어려움 모드에서는 단어 제한이 없으며, 점수를 리더 보드애 입력할 수 있습니다.");
gotoxy(start_x - 10, start_y + 14);
printf("원하는 버튼을 숫자로 입력한 뒤 엔터를 누르세요.");
gotoxy(start_x - 4, start_y + 16);
printf("Esc를 누르면 게임이 종료됩니다.");
}

void clear_word(int x, int y, int size) { // 기존에 있던 단어를 지우는 함수입니다 (단어가 내려갈 때 흔적 지우기용)
gotoxy(x, y);
for (int i = 0; i < size - 1; i++) {
printf(" ");
}
}

void add_word(struct Word* word_list, int size) { // 새로운 단어를 만들어 word_list 배열에 추가 & 화면에 띄우는 함수입니다
for (int i = 0; i < MAX_WORDS; i++) {
if (!word_list[i].alive) {

// 다른 단어들과 겹치지 않는 x좌표 찾기
int x, tries = 0, max_tries = 50;
while (tries < max_tries) {
int fail = 0;
x = MIN_X + rand() % (MAX_X - MIN_X + 1);

for (int j = 0; j < MAX_WORDS; j++) {
if (word_list[j].alive && abs(word_list[j].x - x) < size * 2) // 단어가 화면에 있는지 & 생성될 위치가 단어 길이만큼 겹치지 않는다면
fail = 1;
break;
}

if (!fail) {
break;
}

tries++;
}

int is_dict = rand() % 2;
if (is_dict) {
make_dict_words(word_list[i].text, size);
}
else {
const char* consonants = "bcdfghjklmnpqrstvwxyz";
const char* vowels = "aeiou";
const char* upperconsonants = "BCDFGHJKLMNPQRSTVWXYZ";
const char* uppervowels = "AEIOU";

for (int j = 0; j < size - 1; j++) {
int is_upper = rand() % 2; // 대소문자 결정
int is_consonant = j % 2; // 홀수면 자음, 짝수면 모음

if (is_upper) {
if (is_consonant)
word_list[i].text[j] = upperconsonants[rand() % strlen(upperconsonants)];
else
word_list[i].text[j] = uppervowels[rand() % strlen(uppervowels)];
}
else {
if (is_consonant)
word_list[i].text[j] = consonants[rand() % strlen(consonants)];
else
word_list[i].text[j] = vowels[rand() % strlen(vowels)];
}
}
}

// word_list 데이터 설정
word_list[i].text[size - 1] = '\0';
word_list[i].x = x;
word_list[i].y = 2;
word_list[i].alive = 1;
word_list[i].fast_drop = (rand() % 4) ? 0 : 1; // 나머지가 1,2,3일 때 일반 속도, 나머지가 0일 때 빠른 속도 (25% 확률로 빠른 속도)
word_list[i].bonus = (rand() % 5) ? 0 : 1; // bonus는 20% 확률로 등장합니다.

gotoxy(word_list[i].x, word_list[i].y);
if (word_list[i].bonus == 0)
printf("%s", word_list[i].text); // bonus가 0일 때는 그냥 문자를 출력하고
else
printf("\033[0;31m%s\033[0m", word_list[i].text); // bonus가 1일 때는 빨간색으로 문자를 출력합니다.

break;
}
}

}

void update_words(struct Word* word_list, int size, int speed, int* life_point, int* maingame_running) { // word_list의 단어가 아직 화면에 있는지 없는지를 확인해서 word_list를 업데이트하는 함수입니다
for (int i = 0; i < MAX_WORDS; i++) {
if (word_list[i].alive && speed && word_list[i].fast_drop) { // 만약 단어가 아직 화면에 있다면 & 속도가 빠른 단어라면

clear_word(word_list[i].x, word_list[i].y, size);
word_list[i].y++;

if (word_list[i].y >= GROUND_POS) {
word_list[i].alive = 0;
down_life_point(life_point, maingame_running);
}
else {
gotoxy(word_list[i].x, word_list[i].y);
if (word_list[i].bonus == 0)
printf("%s", word_list[i].text);
else
printf("\033[0;31m%s\033[0m", word_list[i].text); // bonus가 1인 단어는 내려올 때도 빨간색이어야 합니다.
}
}
else if (word_list[i].alive && !speed && !word_list[i].fast_drop) { // 만약 단어가 아직 화면에 있다면 & 속도가 보통인 단어라면
clear_word(word_list[i].x, word_list[i].y, size);
word_list[i].y++;

if (word_list[i].y >= GROUND_POS) {
word_list[i].alive = 0;
down_life_point(life_point, maingame_running);
}
else {
gotoxy(word_list[i].x, word_list[i].y);
if (word_list[i].bonus == 0)
printf("%s", word_list[i].text);
else
printf("\033[0;31m%s\033[0m", word_list[i].text); // bonus가 1인 단어는 내려올 때도 빨간색이어야 합니다.
}
}
}
}

int check_input(char* input, struct Word* word_list, int size, int* life_point) { // 사용자가 입력한 단어와 word_list 안에 있는 단어를 비교하는 함수입니다.
for (int i = 0; i < MAX_WORDS; i++) {
if (word_list[i].alive && strcmp(word_list[i].text, input) == 0) { // 단어가 화면에 있는지 & 입력한 단어가 이 단어와 같다면
word_list[i].alive = 0;
clear_word(word_list[i].x, word_list[i].y, size);
if (word_list[i].bonus) { // 보너스가 1인 단어는 생명바를 하나 채워줍니다.
if (*life_point < START_LIFE_POINT) {
(*life_point)++;
gotoxy(BASE_X + 2, GROUND_POS + 5);
printf("라이프 + 1");
}
}
gotoxy(BASE_X, GROUND_POS + 4);
printf(" 과제 완료! ");
gotoxy(BASE_X, GROUND_POS + 5);
printf(" 제거된 블럭 + 1 ");
Sleep(500);
gotoxy(BASE_X, GROUND_POS + 4);
printf(" ");
gotoxy(BASE_X + 2, GROUND_POS + 5);
printf(" ");
return 1;
}
}
return 0;
}

void show_life(int life_point) {
printf("LIFE\t");
if (life_point > 1) {
for (int i = 0; i < life_point; i++) printf("●");
}
else if (life_point == 1) {
printf("\033[0;31m●\033[0m");
}

return;
}
void down_life_point(int* life_point, int* maingame_running) {
(*life_point)--;
if (*life_point == 0) *maingame_running = 0;
return;
}

void leaderboard_register(struct user_info* users, int block_cnt, int i) {
char your_name[11];
gotoxy(23, 25);
printf("축하합니다! %d등이 되었습니다! 유저의 이름을 적어주세요! (최대 10글자)", i + 1);
gotoxy(53, 27);
hidecursor(0);
scanf("%10s", your_name);
strcpy(users[i].name, your_name);
hidecursor(1);
system("cls");
users[i].score = block_cnt;
}

int check_record(struct user_info* users, int block_cnt) {
for (int i = 0; i < MAX_USERS; i++) {
if (users[i].name[0] == '\0') {
return i + 1;
}
else if (users[i].score < block_cnt) {

users[MAX_USERS - 1].name[0] = '\0';
users[MAX_USERS - 1].score = 0;

for (int j = MAX_USERS - 1; j > i; j--) {
strcpy(users[j].name, users[j - 1].name);
users[j].score = users[j - 1].score;
}
return i + 1;
}
}
return 0;
}

void show_ending(int minute, int second, int block_cnt, int* maingame_running, int* is_replay, int diff, struct user_info* users) {
hidecursor(1);
char ch;
time_t current_time = time(0);
int end_x = 45;
int end_y = 10;
PlaySound(NULL, 0, 0); // 원래 재생되던 배경음악을 종료하고
PlaySound(TEXT(BGM2PATH), NULL, SND_FILENAME | SND_ASYNC); // 게임 오버 배경음악을 재생합니다.
gotoxy(end_x - 3, end_y);
printf("과제 제출에 실패해 F를 받았습니다..");
gotoxy(end_x + 6, end_y + 1);
printf("게임 오버");
gotoxy(end_x + 2, end_y + 4);
printf("제거된 블럭수:%4d", block_cnt);
gotoxy(end_x + 3, end_y + 5);
printf("생존시간: %02d:%02d", minute, second);
Sleep(5000);
gotoxy(end_x - 15, end_y + 5);

int chosen = 1;
int is_newrecord = check_record(users, block_cnt);
ending_menu(chosen, diff, is_newrecord);
while (1) {
if (_kbhit()) {
ch = _getch();
if (ch == '1' || ch == '2' || ch == '3') {
chosen = ch - '0';
ending_menu(chosen, diff, is_newrecord);
}
else if (ch == '\r') {
break;
}
}
}
system("cls");

switch (chosen) {
case 1:
*maingame_running = 1;
*is_replay = 1;
Sleep(1000);
break;
case 2:
*maingame_running = 0;
leaderboard_register(users, block_cnt, is_newrecord - 1);
Sleep(1000);
leaderboard_menu(users);
break;
case 3:
*maingame_running = 0;
Sleep(1000);
break;
}

}

void ending_menu(int chosen, int diff, int is_newrecord) {

int start_x = 13;
int start_y = 20;

for (int i = 1; i <= 3; i++) {
int box_x = start_x + (i - 1) * 30;

if (i == chosen) {
if ((chosen == 2 && diff < 3) || ((chosen == 2 && !is_newrecord))) break;
PlaySound(TEXT(SELSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
gotoxy(box_x, start_y);
printf("ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ");
gotoxy(box_x, start_y + 1);
if (i == 1) {
printf("| 1. 다시 하기 |");
}
if (i == 2 && diff == 3 && is_newrecord) {
printf("| 2. 기록 등록 |");
}
if (i == 3) {
printf("| 3. 메인 메뉴 |");
}
gotoxy(box_x, start_y + 2);
printf("ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ");
}
else {
gotoxy(box_x, start_y);
printf(" ");
gotoxy(box_x, start_y + 1);
if (i == 1) {
printf(" 1. 다시 하기 ");
}
if (i == 2 && diff == 3 && is_newrecord) {
printf(" 2. 기록 등록 ");
}
if (i == 3) {
printf(" 3. 메인 메뉴 ");
}
gotoxy(box_x, start_y + 2);
printf(" ");
}
}
}

void level_up(int* diff, int* block_cnt, int* running, int* is_replay, int* maingame_running, struct Word* word_list, int* size, int* recording_time) {
hidecursor(1);
if (*block_cnt >= NEXT_REQUIREMENT) {
system("cls");
gotoxy(BASE_X - 10, GROUND_POS + 6);
if (*diff < 3) {
PlaySound(TEXT(LVUPSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
printf("레벨 업! 다음 난이도로 이동합니다!");
Sleep(2000);
(*diff)++;
*block_cnt = 0;
Sleep(1000);
for (int i = 0; i < MAX_WORDS; i++) {
word_list[i].alive = 0;
clear_word(word_list[i].x, word_list[i].y, *size);
}
system("cls");
*is_replay = 1;
gotoxy(0, 1);
printf("Esc 눌러서 나가기------------------------------------------------------------------------------------------------------"); //천장
gotoxy(0, GROUND_POS);
printf("-----------------------------------------------------------------------------------------------------------------------"); //땅

}
*recording_time = time(0);
*block_cnt = 0;
}
}
void make_dict_words(char arr[], int size) {
int current_line = 1;
int index = rand() % 100;
char line[10];
if (size == 6) strcpy(arr, size_5_words[index]);
else if (size == 7) strcpy(arr, size_6_words[index]);
else strcpy(arr, size_7_words[index]);

int is_upper = rand() % 2;
if (is_upper) {
for (int i = 0; i < size - 1; i++) arr[i] += 'A' - 'a';
}
}

void intro(int* running) {
gotoxy(35, 4);
PlaySound(TEXT(SCRIPTSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
printf("--- 지구과학 교수님과 영문과 교수님의 실수로.. ---");
Sleep(3000);
PlaySound(TEXT(SCRIPTSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
gotoxy(36, 8);
printf("--- 단어 입력 과제가 하늘에서 내리고 있다. ---");
Sleep(3000);
PlaySound(TEXT(SCRIPTSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
gotoxy(25, 12);
printf("--- 단어가 땅으로 떨어지기 전에, 단어를 정확히 입력하여 제출해야 한다. ---");
Sleep(3000);
PlaySound(TEXT(SCRIPTSOUNDPATH), NULL, SND_FILENAME | SND_ASYNC);
gotoxy(30, 16);
printf("--- 영타에 능한 컴공과 학생이 되어, 과제를 모두 완수해 보자! ---");
Sleep(3000);
gotoxy(40, 20);
printf(" 아무 키나 눌러 계속.. ");
if (_getch()) {
system("cls");
*running = 1;
}
}