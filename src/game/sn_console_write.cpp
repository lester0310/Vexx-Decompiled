// Console output of the C library (0x800032A0 - 0x80003374)
//
// SN Systems library code (libsn), not game code. It was built with small-data addressing, so this unit uses -G8.

extern "C" {

extern int lbl_8031FE40; // 1 until the serial console is ready

int InitializeUART(...);                    // InitializeUART
int WriteUARTN(const char* pText, int length); // WriteUARTN
int PCwrite(...);                    // host call: write to a file of the debugger
int PCread(...);                    // host call: exit

// 0x800032A0: write text to the serial console
// Name INFERRED (not recovered): describes what the code does.
int WriteToConsole__FPCci(const char* pText, int length)
{
    if (lbl_8031FE40) {
        lbl_8031FE40 = 0;
        InitializeUART(0);
    }
    WriteUARTN(pText, length);
    return length;
}

// 0x800032FC: write. Files 1 and 2 (output and errors) go to the console, all others to the debugger
int write(int file, const char* pText, int length)
{
    if (file == 1 || file == 2)
        return WriteToConsole__FPCci(pText, length);
    if (file == 0)
        return -1;
    return PCwrite(file, pText, length);
}

// 0x80003350: a call to the host (number 4 of the debugger stub, reading a file); the other arguments stay in their registers
// Name from the official library, identified by use; not in the PS2 symbols.
void read(int code)
{
    PCread(code);
}

}
