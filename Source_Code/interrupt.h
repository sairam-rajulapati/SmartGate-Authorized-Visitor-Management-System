// External declaration of the administrator request flag
// volatile ensures the compiler does not optimize away repeated accesses
extern volatile int admin_request;

// Function declaration to initialize External Interrupt 1 (EINT1)
void EINT1_Init(void);
