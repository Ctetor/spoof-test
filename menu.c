#include <windows.h>
#include <stdio.h>

// Коды из identity.h
#define RT_DEVICE_TYPE 0x9C40UL
#define RT_OP(fn) ((unsigned long)((RT_DEVICE_TYPE << 16) | (((unsigned long)(fn)) << 2)))
#define RT_OP_PROBE   RT_OP(0x800)
#define RT_OP_SERIAL  RT_OP(0x801)
#define RT_OP_DISABLE RT_OP(0x804)

// Имя устройства (если не сработает, мы его поменяем, посмотрев в transport.c)
#define DEVICE_NAME L"\\\\.\\FeloniousSpoofer" 

typedef struct _RS_PROBE_REQUEST {
    ULONG Key;
    ULONG Magic;
} RS_PROBE_REQUEST;

typedef struct _RS_PROBE_REPLY {
    ULONG Magic;
    ULONG Version;
} RS_PROBE_REPLY;

typedef struct _RS_SERIAL_REQUEST {
    ULONG Key;
    ULONG Disk;
    CHAR  Serial[64];
    CHAR  Model[40];
    CHAR  Revision[16];
} RS_SERIAL_REQUEST;

// Функция для отправки команд
void send_probe(HANDLE hDevice) {
    RS_PROBE_REQUEST req = { 0x52A91C7B, 0x52535046 };
    RS_PROBE_REPLY reply = {0};
    DWORD bytes = 0;
    
    if (DeviceIoControl(hDevice, RT_OP_PROBE, &req, sizeof(req), &reply, sizeof(reply), &bytes, NULL)) {
        printf("[+] Probe OK! Driver Version: %lu\n", reply.Version);
    } else {
        printf("[!] Probe failed. Error: %lu\n", GetLastError());
    }
}

void spoof_disk(HANDLE hDevice) {
    RS_SERIAL_REQUEST req = { 0x52A91C7B, 0 }; // 0 = первый диск
    strcpy_s(req.Serial, sizeof(req.Serial), "NEW_FAKE_SERIAL_123");
    strcpy_s(req.Model, sizeof(req.Model), "FAKE_MODEL");
    strcpy_s(req.Revision, sizeof(req.Revision), "1.0");
    DWORD bytes = 0;

    if (DeviceIoControl(hDevice, RT_OP_SERIAL, &req, sizeof(req), NULL, 0, &bytes, NULL)) {
        printf("[+] Disk serial spoof command sent!\n");
    } else {
        printf("[!] Disk spoof failed. Error: %lu\n", GetLastError());
    }
}

int main() {
    int choice;
    while (1) {
        printf("\n=== ROB RUN Spoofer Menu ===\n");
        printf("1. Check Driver (Probe)\n");
        printf("2. Spoof Disk Serial (Test)\n");
        printf("3. Disable Driver (Unload)\n");
        printf("4. Exit\n");
        printf("Choice: ");
        scanf_s("%d", &choice);

        if (choice == 4) return 0;

        // Открываем устройство
        HANDLE hDevice = CreateFileW(DEVICE_NAME, GENERIC_WRITE | GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
        if (hDevice == INVALID_HANDLE_VALUE) {
            printf("[!] Could not open driver. Is it loaded via KDMapper?\n");
            continue;
        }

        if (choice == 1) send_probe(hDevice);
        else if (choice == 2) spoof_disk(hDevice);
        else if (choice == 3) {
            DWORD bytes = 0;
            ULONG key = 0x52A91C7B;
            DeviceIoControl(hDevice, RT_OP_DISABLE, &key, sizeof(key), NULL, 0, &bytes, NULL);
            printf("[+] Driver disabled.\n");
        }

        CloseHandle(hDevice);
    }
    return 0;
}