#define N 100000
double a[N], b[N], c[N];
long lx[N];

void independent(void) {
    for (int i=0;i<N;i++) a[i]=b[i]+c[i];
}
void prefix(void) {
    for (int i=1;i<N;i++) a[i]=a[i-1]+b[i];
}
double dsum(void) {
    double s=0.0;
    for (int i=0;i<N;i++) s+=a[i];
    return s;
}
long isum(void) {
    long s=0;
    for (int i=0;i<N;i++) s+=lx[i];
    return s;
}
void may_alias(double *x,double *y,int n) {
    for (int i=0;i<n;i++) x[i]=y[i]*2.0;
}
void no_alias(double *restrict x,double *restrict y,int n) {
    for (int i=0;i<n;i++) x[i]=y[i]*2.0;
}
