define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

/*
쇼핑몰 재고 관리 프로젝트
최종 요구사항 (2024.11.07) 기준 구현
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

 // 최대 상품 개수 5개로 고정 
#define MAX_PRODUCTS 5
#define MAX_NAME_LENGTH 50
#define FILENAME "products.dat"

// 상품 정보 구조체 
struct Product {
    int id;                     // 상품 ID
    char name[MAX_NAME_LENGTH]; // 상품명
    int price;                  // 상품가격
    int stock;                  // 누적 입고량
    int sales;                  // 누적 판매량
    long long totalSalesAmount; // 총판매금액 (price * sales)
};

// 전역 변수로 상품 배열과 현재 상품 개수 관리
struct Product products[MAX_PRODUCTS];
int productCount = 0;

// 함수 프로토타입 선언
void showMenu();
void handleStock();
void handleSell();
void showIndividualStatus();
void showOverallStatus();
void saveProducts();
void loadProducts();
void clearInputBuffer();
int findProductIndex(int id);

int main() {
    // 프로그램 시작 시 저장된 파일이 있으면 가져오기 
    // 파일이 없으면 productCount는 0으로 유지됨
    loadProducts();

    int choice = 0;

    while (1) {
        showMenu();
        int scanResult = scanf("%d", &choice);

        // 숫자 입력이 아닌 경우
        if (scanResult != 1) {
            clearInputBuffer();
            printf("잘못된 입력입니다. 1-7 사이의 숫자를 입력하세요.\n\n");
            continue;
        }
        clearInputBuffer(); // 입력 버퍼(엔터키) 비우기

        switch (choice) {
        case 1: // 입고 
            handleStock();
            break;
        case 2: // 판매 
            handleSell();
            break;
        case 3: // 개별현황 
            showIndividualStatus();
            break;
        case 4: // 전체현황 
            showOverallStatus();
            break;
        case 5: // 상품정보저장 
            saveProducts();
            break;
        case 6: // 상품정보가져오기 
            loadProducts();
            break;
        case 7: // 종료 
            printf("프로그램을 종료합니다.\n");
            return 0; // 프로그램 종료
        default:
            printf("잘못된 선택입니다. 1-7 사이의 숫자를 입력하세요.\n");
        }
        printf("\n");
    }

    return 0;
}

// 1. 메뉴 출력 함수
void showMenu() {
    printf("========================================\n");
    printf("[쇼핑몰 관리 프로그램]\n");
    printf("1. 입고\n");
    printf("2. 판매\n");
    printf("3. 개별현황\n");
    printf("4. 전체현황\n");
    printf("5. 상품정보저장\n");
    printf("6. 상품정보가져오기\n");
    printf("7. 종료\n");
    printf("========================================\n");
    printf("> 원하는 메뉴를 선택하세요: ");
}

// 2. 입고 처리 함수 
void handleStock() {
    printf("상품ID : ");
    int id;
    scanf("%d", &id);
    clearInputBuffer();

    int index = findProductIndex(id);

    if (index != -1) { // 기존 상품 업데이트 
        printf("상품명 : ");
        fgets(products[index].name, MAX_NAME_LENGTH, stdin);
        products[index].name[strcspn(products[index].name, "\n")] = 0; // 개행 문자 제거

        printf("입고량 : ");
        int stockQty;
        scanf("%d", &stockQty);
        clearInputBuffer();
        products[index].stock += stockQty; // 누적 입고

        printf("판매가격 : ");
        scanf("%d", &products[index].price);
        clearInputBuffer();

        printf("기존 상품 ID(%d) 정보가 업데이트되었습니다.\n", id);

    }
    else { // 신규 상품 생성 
        if (productCount >= MAX_PRODUCTS) {
            printf("상품 갯수 초과입니다. (최대 5개)\n"); // [cite: 167, 173]
            return;
        }

        index = productCount; // 새 인덱스
        products[index].id = id;

        printf("상품명 : ");
        fgets(products[index].name, MAX_NAME_LENGTH, stdin);
        products[index].name[strcspn(products[index].name, "\n")] = 0;

        printf("입고량 : ");
        scanf("%d", &products[index].stock);
        clearInputBuffer();

        printf("판매가격 : ");
        scanf("%d", &products[index].price);
        clearInputBuffer();

        products[index].sales = 0; // 신규 상품이므로 판매량 0
        products[index].totalSalesAmount = 0; // 총 판매금액 0

        productCount++; // 상품 개수 증가
        printf("신규 상품 ID(%d)이(가) 생성되었습니다.\n", id);
    }
}

// 3. 판매 처리 함수 
void handleSell() {
    printf("상품ID : ");
    int id;
    scanf("%d", &id);
    clearInputBuffer();

    int index = findProductIndex(id);

    if (index == -1) {
        printf("오류: 해당 ID의 상품이 없습니다.\n"); // 
        return;
    }

    printf("판매량 : ");
    int salesQty;
    scanf("%d", &salesQty);
    clearInputBuffer();

    if (salesQty <= 0) {
        printf("오류: 판매량은 0보다 커야 합니다.\n");
        return;
    }

    int currentInventory = products[index].stock - products[index].sales;
    if (salesQty > currentInventory) {
        printf("오류: 재고가 부족합니다. (현재 재고: %d)\n", currentInventory);
        return;
    }

    // 판매량 및 총 판매금액 업데이트
    products[index].sales += salesQty;
    products[index].totalSalesAmount = (long long)products[index].sales * products[index].price;
    printf("상품 ID(%d) %d개 판매가 완료되었습니다.\n", id, salesQty);
}

// 4. 개별 상품 현황 출력 함수 
void showIndividualStatus() {
    printf("상품ID : ");
    int id;
    scanf("%d", &id);
    clearInputBuffer();

    int index = findProductIndex(id);

    if (index == -1) {
        printf("오류: 해당 ID의 상품이 없습니다.\n");
        return;
    }

    // 상품 정보 출력 
    printf("\n--- [개별 상품 현황 (ID: %d)] ---\n", id);
    printf("  상품명       : %s\n", products[index].name);
    printf("  상품가격     : %d원\n", products[index].price);
    printf("  총 입고량    : %d\n", products[index].stock);
    printf("  총 판매량    : %d\n", products[index].sales);
    printf("  현재 재고    : %d\n", products[index].stock - products[index].sales);
    printf("  총 판매금액  : %lld원\n", products[index].totalSalesAmount);
    printf("----------------------------------\n");
}

// 5. 전체 상품 현황 출력 함수 [cite: 185]
void showOverallStatus() {
    if (productCount == 0) {
        printf("등록된 상품이 없습니다.\n");
        return;
    }

    long long totalStock = 0;
    long long totalSales = 0;
    int maxSales = -1, minSales = -1;
    int maxSalesIndex = -1, minSalesIndex = -1;

    for (int i = 0; i < productCount; i++) {
        totalStock += products[i].stock;
        totalSales += products[i].sales;

        // 최대/최소 판매량 상품 찾기
        if (maxSales == -1 || products[i].sales > maxSales) {
            maxSales = products[i].sales;
            maxSalesIndex = i;
        }
        if (minSales == -1 || products[i].sales < minSales) {
            minSales = products[i].sales;
            minSalesIndex = i;
        }
    }

    long long totalInventory = totalStock - totalSales;
    double salesRate = (totalStock == 0) ? 0.0 : ((double)totalSales / totalStock) * 100.0;

    // 09/26, 10/03자 문서의 출력 형식 참조 [cite: 132-137]
    printf("\n--- [전체 상품 현황] ---\n");
    printf("재고수량: %lld\n", totalInventory);
    printf("총 판매량: %lld (판매율: %.2f%%)\n", totalSales, salesRate);

    if (maxSalesIndex != -1) {
        printf("가장 많이 판매된 상품 : ID %d, 상품명 : %s, 판매량 %d\n",
            products[maxSalesIndex].id, products[maxSalesIndex].name, products[maxSalesIndex].sales);
    }
    if (minSalesIndex != -1) {
        printf("가장 적게 판매된 상품 : ID %d, 상품명 : %s, 판매량 %d\n",
            products[minSalesIndex].id, products[minSalesIndex].name, products[minSalesIndex].sales);
    }

    // 재고 부족 경고 (2개 이하) [cite: 41]
    printf("\n--- [재고 부족 경고 (2개 이하)] ---\n");
    int lowStockCount = 0;
    for (int i = 0; i < productCount; i++) {
        int currentInventory = products[i].stock - products[i].sales;
        if (currentInventory <= 2) {
            printf("상품 ID %d : 상품명: %s, 재고부족(%d)\n",
                products[i].id, products[i].name, currentInventory);
            lowStockCount++;
        }
    }
    if (lowStockCount == 0) {
        printf("재고 부족 상품이 없습니다.\n");
    }
    printf("----------------------------------\n");
}

// 6. 상품 정보 파일에 저장 
void saveProducts() {
    FILE* fp = fopen(FILENAME, "wb"); // 바이너리 쓰기 모드
    if (fp == NULL) {
        printf("오류: 파일을 저장할 수 없습니다.\n");
        return;
    }

    // 1. 현재 상품 개수(productCount)를 파일에 쓴다.
    fwrite(&productCount, sizeof(int), 1, fp);

    // 2. 상품 배열(products)을 productCount 개수만큼 쓴다.
    fwrite(products, sizeof(struct Product), productCount, fp);

    fclose(fp);
    printf("상품 정보 %d개가 %s에 성공적으로 저장되었습니다.\n", productCount, FILENAME);
}

// 7. 파일에서 상품 정보 가져오기 
void loadProducts() {
    FILE* fp = fopen(FILENAME, "rb"); // 바이너리 읽기 모드
    if (fp == NULL) {
        printf("저장된 파일(%s)이 없습니다. 새 프로그램으로 시작합니다.\n", FILENAME);
        productCount = 0; // 상품 개수 초기화
        return;
    }

    // 1. 파일에서 상품 개수를 먼저 읽어온다.
    int loadedCount = 0;
    fread(&loadedCount, sizeof(int), 1, fp);

    if (loadedCount < 0 || loadedCount > MAX_PRODUCTS) {
        printf("오류: 파일 데이터가 손상되었습니다. 프로그램을 초기화합니다.\n");
        fclose(fp);
        productCount = 0; // 손상된 경우 초기화
        return;
    }

    // 2. 읽어온 개수(loadedCount)만큼 상품 데이터를 읽어온다.
    fread(products, sizeof(struct Product), loadedCount, fp);
    productCount = loadedCount; // 전역 상품 개수 업데이트

    fclose(fp);
    printf("상품 정보 %d개를 %s에서 성공적으로 가져왔습니다.\n", productCount, FILENAME);
}

// 8. 입력 버퍼를 비우는 헬퍼 함수
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 9. ID로 상품 배열의 인덱스를 찾는 헬퍼 함수
// (찾으면 인덱스(0~4) 반환, 못 찾으면 -1 반환)
int findProductIndex(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            return i;
        }
    }
    return -1; // -1은 "찾지 못함"을 의미
}

