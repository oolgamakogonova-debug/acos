#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *next;
};

int main() {
  struct Node *head = malloc(sizeof(struct Node));
  struct Node *ptr = head;

  while (1) {
    int x;
    scanf("%d", &x);
    if (x == 0)
      break;

    ptr->next = malloc(sizeof(struct Node));
    ptr->next->data = x;
    ptr->next->next = NULL;

    ptr = ptr->next;
  }

  struct Node *cur = head->next, *prev = NULL, *next = NULL;
  while (cur != NULL) {
    next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  head = prev;

  printf("\n");
  for (struct Node *node = head; node != NULL; node = node->next)
    printf("%d\n", node->data);

  while (head != NULL) {
    struct Node *tmp = head;
    head = head->next;
    free(tmp);
  }
  return 0;
}
