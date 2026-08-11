/*
 * Browser History Simulator using Stack
 * -------------------------------------
 * Two stacks are used:
 *   backStack    -> stores previously visited pages
 *   forwardStack -> stores pages available for "Forward" navigation
 */

#include <stdio.h>
#include <string.h>

#define MAX 100          // maximum pages a stack can hold
#define URL_LEN 100       // max length of a URL string

typedef struct {
    char pages[MAX][URL_LEN];
    int top;
} Stack;

Stack backStack, forwardStack;
char currentPage[URL_LEN] = "home.com";

// ---------- Stack Operations ----------

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

void push(Stack *s, char *page) {
    if (isFull(s)) {
        printf("History limit reached, cannot store more pages.\n");
        return;
    }
    s->top++;
    strcpy(s->pages[s->top], page);
}

// pop returns the popped value into 'result'
void pop(Stack *s, char *result) {
    strcpy(result, s->pages[s->top]);
    s->top--;
}

void clearStack(Stack *s) {
    s->top = -1;
}

// ---------- Browser Actions ----------

void visitPage(char *url) {
    push(&backStack, currentPage);   // save current page in back history
    strcpy(currentPage, url);        // move to new page
    clearStack(&forwardStack);       // forward history is invalidated
    printf("Visited: %s\n", currentPage);
}

void goBack() {
    if (isEmpty(&backStack)) {
        printf("No previous page. Already at the oldest page.\n");
        return;
    }
    char temp[URL_LEN];
    push(&forwardStack, currentPage);   // save current page for forward
    pop(&backStack, temp);              // get previous page
    strcpy(currentPage, temp);
    printf("Went Back to: %s\n", currentPage);
}

void goForward() {
    if (isEmpty(&forwardStack)) {
        printf("No forward page available.\n");
        return;
    }
    char temp[URL_LEN];
    push(&backStack, currentPage);      // save current page for back
    pop(&forwardStack, temp);           // get forward page
    strcpy(currentPage, temp);
    printf("Went Forward to: %s\n", currentPage);
}

void displayHistory() {
    printf("\n--- Back History (most recent first) ---\n");
    if (isEmpty(&backStack)) {
        printf("(empty)\n");
    } else {
        for (int i = backStack.top; i >= 0; i--)
            printf("%d. %s\n", backStack.top - i + 1, backStack.pages[i]);
    }

    printf("\n--- Current Page ---\n%s\n", currentPage);

    printf("\n--- Forward History ---\n");
    if (isEmpty(&forwardStack)) {
        printf("(empty)\n");
    } else {
        for (int i = forwardStack.top; i >= 0; i--)
            printf("%d. %s\n", forwardStack.top - i + 1, forwardStack.pages[i]);
    }
    printf("\n");
}

// ---------- Main Menu ----------

int main() {
    initStack(&backStack);
    initStack(&forwardStack);

    int choice;
    char url[URL_LEN];

    do {
        printf("\n===== Browser History Simulator =====\n");
        printf("1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Display History\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter URL to visit: ");
                scanf("%s", url);
                visitPage(url);
                break;
            case 2:
                goBack();
                break;
            case 3:
                goForward();
                break;
            case 4:
                displayHistory();
                break;
            case 5:
                printf("Exiting... Goodbye!\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    } while (choice != 5);

    return 0;
}