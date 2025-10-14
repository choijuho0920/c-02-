#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include <string.h>

// 상품 개수를 5개로 고정
#define MAX_PRODUCTS 5

// 상품 정보를 담을 구조체 정의 (요구사항 반영)
typedef struct {
    int id;               // 상품 ID (1부터 시작, 배열 인덱스 아님)
    char name[50];        // 상품명
    int price;            // 상품 가격 (새로 추가)
    int in_stock;         // 입고 수량 (누적)
    int sold;             // 판매 수량 (누적)
    int inventory;        // 현재 재고 수량 (in_stock - sold)
    long long total_sales; // 총 판매 금액 (새로 추가)
} Product;

// 함수 프로토타입 선언
void Menu();
void initialize_products(int n, Product products[]);
void all_stock(int n, Product products[]);
void sell_product(int n, Product products[]); // '판매' 기능 개편
void individual_status(int n, Product products[]); // '개별 상품 정보' 기능 (3번)
void display_status(int n, Product products[]);    // '전체 현황' 기능 (4번)
void lack(int n, Product products[]);
void find_max_min_sold(int n, Product products[]);

// --- Main 함수 ---

int main(void) {
    // 상품 개수를 5개로 고정
    const int n = MAX_PRODUCTS;
    Product products[MAX_PRODUCTS];
    char ch;

    // 상품 정보 초기화 및 입력
    initialize_products(n, products);

    while (1) {
        Menu();
        scanf(" %c", &ch);

        if (ch == '5') {
            printf("프로그램을 종료합니다.\n");
            break;
        }

        switch (ch) {
        case '1': // 입고
            printf("입고수량 입력 : 전체 상품 입고수량 입력 1, 개별 상품 입력 2를 선택\n");
            char menu_1;
            scanf(" %c", &menu_1);

            if (menu_1 == '1') {
                all_stock(n, products);
            }
            else if (menu_1 == '2') {
                int i;
                int amount;
                printf("상품ID (1~%d): ", n);
                scanf("%d", &i);

                if (i > 0 && i <= n) {
                    printf("상품명: %s, 현재 재고: %d\n", products[i - 1].name, products[i - 1].inventory);
                    printf("입고수량: ");
                    scanf("%d", &amount);
                    products[i - 1].in_stock += amount;
                    products[i - 1].inventory = products[i - 1].in_stock - products[i - 1].sold; // 재고 갱신
                }
                else {
                    printf("잘못된 상품 ID입니다.\n");
                }
            }
            else {
                printf("잘못된 메뉴 선택입니다.\n");
            }
            break;

        case '2': // 판매
            sell_product(n, products);
            break;

        case '3': // 개별 상품 정보 (새 메뉴)
            individual_status(n, products);
            break;

        case '4': // 전체 현황 (메뉴 번호 변경)
            display_status(n, products);
            break;

        default:
            printf("올바른 메뉴 값을 입력하세요.\n");
            break;
        }
    }
    return 0;
}

// --- 함수 구현 ---

void Menu() {
    printf("\n[쇼핑몰 관리 프로그램]\n");
    // 메뉴 개편: 1. 입고 | 2. 판매 | 3. 개별상품정보 | 4. 전체현황 | 5. 종료
    printf("1. 입고 | 2. 판매 | 3. 개별 상품 정보 | 4. 전체 현황 | 5. 종료\n");
    printf("메뉴 선택: ");
}

void initialize_products(int n, Product products[]) {
    printf("--- 상품 초기 정보 입력 ---\n");
    for (int j = 0; j < n; j++) {
        products[j].id = j + 1; // ID 설정

        // 상품명 입력
        printf("상품 ID %d의 이름 (띄어쓰기 없이): ", j + 1);
        scanf("%s", products[j].name);

        // 상품 가격 입력
        printf("상품 ID %d의 가격: ", j + 1);
        scanf("%d", &products[j].price);

        // 초기 수량 및 금액 0으로 초기화
        products[j].in_stock = 0;
        products[j].sold = 0;
        products[j].inventory = 0;
        products[j].total_sales = 0;
    }
    printf("--------------------------\n");
}

// 2. 판매 메뉴 기능
void sell_product(int n, Product products[]) {
    int i;
    int amount;
    printf("\n<<판매 메뉴 실행>>\n");
    printf("상품ID (1~%d): ", n);
    scanf("%d", &i);

    if (i > 0 && i <= n) {
        int index = i - 1;
        printf("상품명: %s, 가격: %d원, 현재 재고: %d\n",
            products[index].name, products[index].price, products[index].inventory);

        printf("판매량: ");
        scanf("%d", &amount);

        // 재고 확인 및 판매 처리
        products[index].inventory = products[index].in_stock - products[index].sold; // 최신 재고 계산

        if (products[index].inventory < amount) {
            printf("[에러] 재고 부족! 현재 재고(%d)보다 많은 수량을 판매할 수 없습니다.\n", products[index].inventory);
        }
        else if (amount < 0) {
            printf("[에러] 판매 수량은 0 이상이어야 합니다.\n");
        }
        else {
            products[index].sold += amount;
            products[index].inventory -= amount;

            // 총 판매 금액 계산 (가격 * 판매량)
            products[index].total_sales += (long long)products[index].price * amount;
            printf("판매 완료. 상품 ID %d의 현재 총 판매 금액: %lld원\n", products[index].id, products[index].total_sales);
        }
    }
    else {
        printf("[에러] 상품ID 입력 오류! 유효한 상품 ID를 입력해주세요.\n");
    }
}

// 3. 개별 상품 정보 기능
void individual_status(int n, Product products[]) {
    int i;
    printf("\n<<개별 상품 정보 메뉴 실행>>\n");
    printf("상품 ID (1~%d)를 입력하세요: ", n);
    scanf("%d", &i);

    if (i > 0 && i <= n) {
        int index = i - 1;
        // 재고 최신화
        products[index].inventory = products[index].in_stock - products[index].sold;

        printf("\n--- 상품 ID %d 상세 정보 ---\n", products[index].id);
        printf("상품명: %s\n", products[index].name);
        printf("상품 가격: %d원\n", products[index].price);
        printf("입고 수량: %d\n", products[index].in_stock);
        printf("판매 수량: %d\n", products[index].sold);
        printf("현재 재고: %d\n", products[index].inventory);
        printf("총 판매 금액: %lld원\n", products[index].total_sales);
        printf("------------------------------\n");
    }
    else {
        printf("[에러] 잘못된 상품 ID입니다.\n");
    }
}

// 4. 전체 현황 기능
void display_status(int n, Product products[]) {
    long long total_all_sales = 0;
    int total_all_sold = 0;
    int total_all_stock = 0;

    // 재고 수량 계산 및 출력
    printf("\n--- 전체 현황 ---\n");
    printf("ID | 상품명 | 가격 | 입고량 | 판매량 | 재고량 | 총 판매 금액\n");
    printf("---|--------|------|--------|--------|--------|--------------\n");

    for (int j = 0; j < n; j++) {
        products[j].inventory = products[j].in_stock - products[j].sold;

        printf("%2d | %-6s | %4d | %5d | %5d | %5d | %12lld\n",
            products[j].id,
            products[j].name,
            products[j].price,
            products[j].in_stock,
            products[j].sold,
            products[j].inventory,
            products[j].total_sales);

        total_all_sold += products[j].sold;
        total_all_stock += products[j].in_stock;
        total_all_sales += products[j].total_sales;
    }
    printf("----------------------------------------------------------------\n");

    // 총 판매량 및 판매율 출력
    printf("전체 총 판매량: %d\n", total_all_sold);
    printf("전체 총 판매 금액: %lld원\n", total_all_sales);

    if (total_all_stock > 0) {
        double rate = ((double)total_all_sold / total_all_stock) * 100;
        printf("전체 판매율: %.2f%%\n", rate);
    }
    else {
        printf("전체 판매율: 0.00%% (총 입고 수량 0)\n");
    }

    // 가장 많이/적게 판매된 상품 찾기 (기존 기능 유지)
    find_max_min_sold(n, products);

    // 재고 부족 알림 (기존 기능 유지)
    lack(n, products);
}

// (나머지 도우미 함수들은 요구사항에 맞춰 간결하게 수정/유지)

void all_stock(int n, Product products[]) {
    printf("전체 상품의 입고수량을 입력:\n");
    for (int i = 0; i < n; i++) {
        int amount;
        printf("상품 ID %d (%s) 입고 수량: ", i + 1, products[i].name);
        scanf("%d", &amount);
        products[i].in_stock += amount;
        products[i].inventory = products[i].in_stock - products[i].sold; // 재고 갱신
    }
}

void find_max_min_sold(int n, Product products[]) {
    if (n == 0) return;

    int max_sold_val = products[0].sold;
    int max_sold_id = products[0].id;
    int min_sold_val = products[0].sold;
    int min_sold_id = products[0].id;

    for (int j = 1; j < n; j++) {
        if (products[j].sold > max_sold_val) {
            max_sold_val = products[j].sold;
            max_sold_id = products[j].id;
        }
        if (products[j].sold < min_sold_val) {
            min_sold_val = products[j].sold;
            min_sold_id = products[j].id;
        }
    }
    printf("가장 많이 판매된 상품: ID %d (%s), 판매량 %d\n",
        max_sold_id, products[max_sold_id - 1].name, max_sold_val);
    printf("가장 적게 판매된 상품: ID %d (%s), 판매량 %d\n",
        min_sold_id, products[min_sold_id - 1].name, min_sold_val);
}

void lack(int n, Product products[]) {
    printf("\n--- 재고 부족 알림 (재고 3개 미만) ---\n");
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (products[i].inventory < 3) {
            printf("상품 ID %d (%s) : 재고부족(%d)\n", products[i].id, products[i].name, products[i].inventory);
            count++;
        }
    }
    if (count == 0) {
        printf("재고 부족 상품이 없습니다.\n");
    }
    printf("--------------------------------------\n");
}
