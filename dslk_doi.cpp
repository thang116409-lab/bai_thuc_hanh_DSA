#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char ten[30];
    int masv;
    float d1, d2, d3;
} Data;
typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;
typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;
void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}
int emptyList(LList L) {
    return (L.spt == 0);
}
void nhapdl(Data *x) {
    printf("Nhap masv (<=0 de huy): ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ten: ");
        getchar();
        fgets(x->ten, sizeof(x->ten), stdin);
        x->ten[strcspn(x->ten, "\n")] = '\0';
        printf("Nhap diem mon thu nhat: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon thu hai: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon thu ba: ");
        scanf("%f", &(x->d3));
    }
}

float dtb(Data x) {
    return (x.d1 + x.d2 + x.d3) / 3;
}

void xuatdl(Data x) {
    printf("Ten: %s; Ma sv: %d; D1: %.2f; D2: %.2f; D3: %.2f; DTB: %.2f\n",
           x.ten, x.masv, x.d1, x.d2, x.d3, dtb(x));
}

void processList(LList L) {
    Node *pp = L.pHead;
    if (pp == NULL) {
        printf("\nDanh sach rong!\n");
        return;
    }
    while (pp != NULL) {
        xuatdl(pp->infor);
        pp = pp->next;
    }
}

void insert_Head(LList *L, Data x) {
    Node *pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pHead->prev = pp;
        pp->next = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}

void insert_Tail(LList *L, Data x) {
    Node *pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->next = pp;
        pp->prev = L->pTail;
        L->pTail = pp;
    }
    L->spt++;
}
void insert_After(LList *L, Node *q, Data x) {
    if (q == NULL) return;
    if (q == L->pTail) {
        insert_Tail(L, x);
        return;
    }
    Node *pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = q->next;
    q->next->prev = pp;
    q->next = pp;
    pp->prev = q;
    L->spt++;
}
Node* search(LList L, int maCanTim) {
    Node *pp = L.pHead;
    while (pp != NULL) {
        if (pp->infor.masv == maCanTim)
            return pp;
        pp = pp->next;
    }
    return NULL;
}

void del_Head(LList *L) {
    if (emptyList(*L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L->pHead;
    L->pHead = pp->next;
    if (L->pHead != NULL) L->pHead->prev = NULL;
    free(pp);
    L->spt--;
    if (L->pHead == NULL) L->pTail = NULL;
    printf("Da xoa sinh vien dau danh sach!\n");
}
void delete_Tail(LList *L) {
    if (emptyList(*L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L->pTail;
    L->pTail = pp->prev;
    if (L->pTail != NULL) L->pTail->next = NULL;
    free(pp);
    L->spt--;
    if (L->pTail == NULL) L->pHead = NULL;
    printf("Da xoa sinh vien cuoi danh sach!\n");
}
void delete_ByID(LList *L, int maSV) {
    if (emptyList(*L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *p = search(*L, maSV);
    if (p == NULL) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }
    if (p == L->pHead) {
        del_Head(L);
        return;
    }
    if (p == L->pTail) {
        delete_Tail(L);
        return;
    }
    p->prev->next = p->next;
    p->next->prev = p->prev;
    free(p);
    L->spt--;
    printf("Da xoa sinh vien co ma %d\n", maSV);
}

int main() {
    LList L;
    Data x;
    int kt = 0;
    initList(&L);
    do {
        printf("\n1. Them vao dau");
        printf("\n2. Them vao cuoi");
        printf("\n3. Them sau mot sinh vien");
        printf("\n4. Tim sinh vien theo ma");
        printf("\n5. Xoa dau danh sach");
        printf("\n6. Xoa cuoi danh sach");
        printf("\n7. Xoa sinh vien theo ma");
        printf("\n8. Hien thi danh sach");
        printf("\n0. Thoat");
        printf("\nNhap lua chon: ");
        int chon;
        scanf("%d", &chon);

        switch (chon) {
        case 1:
            nhapdl(&x);
            if (x.masv > 0)
                insert_Head(&L, x);
            break;

        case 2:
            nhapdl(&x);
            if (x.masv > 0)
                insert_Tail(&L, x);
            break;
        case 3: {
            int ma;
            printf("Nhap ma sinh vien can chen sau: ");
            scanf("%d", &ma);
            Node *q = search(L, ma);
            if (q == NULL) {
                printf("Khong tim thay sinh vien!\n");
            } else {
                printf("Nhap thong tin sinh vien moi:\n");
                nhapdl(&x);
                if (x.masv > 0)
                    insert_After(&L, q, x);
            }
            break;
        }
        case 4: {
            int ma;
            printf("Nhap ma sinh vien can tim: ");
            scanf("%d", &ma);
            Node *p = search(L, ma);
            if (p == NULL)
                printf("Khong tim thay sinh vien!\n");
            else
                xuatdl(p->infor);
            break;
        }

        case 5:
            del_Head(&L);
            break;
        case 6:
            delete_Tail(&L);
            break;
        case 7: {
            int ma;
            printf("Nhap ma sinh vien can xoa: ");
            scanf("%d", &ma);
            delete_ByID(&L, ma);
            break;
        }
        case 8:
            processList(L);
            break;
        case 0:
            printf("Tam biet!\n");
            kt = 1;
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);

    return 0;
}
