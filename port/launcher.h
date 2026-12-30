/* The choice between SAORIN.EXE and LVNSX.EXE, and starting the other program (launcher.c). */
#ifndef LAUNCHER_H
#define LAUNCHER_H
int  launcher(const char *self, const char *dir, const char *save);   /* 0: this one's game; 1: end now */
void next_back(const char *prog, const char *dir, const char *save);  /* prog comes when this program ends */
void next_go(void);       /* called at the very end */
int  next_can(void);
#endif
