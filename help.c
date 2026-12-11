int n = atoi(in), is_prime = (n > 1);
for (int i = 2; i * i <= n; i++) {
    if (n % i == 0) { is_prime = 0; break; }
}
snprintf(out, sizeof(out), "%s", is_prime ? "Prime" : "Not Prime");
----------------------------------------------------------------------
  int l = 0, r = strlen(in) - 1, is_pal = 1;
while (l < r) {
    if (in[l++] != in[r--]) { is_pal = 0; break; }
}
snprintf(out, sizeof(out), "%s", is_pal ? "Palindrome" : "Not Palindrome");
----------------------------------------------------------------------
  int n = atoi(in);
snprintf(out, sizeof(out), "%s", (n % 2 == 0) ? "Even" : "Odd");
--------fibonacci till nth no-----------------------------------------
  int n = atoi(in), a = 0, b = 1, pos = 0;
out[0] = '\0';
while (a <= n && pos < (int)sizeof(out) - 12) {
    pos += snprintf(out + pos, sizeof(out) - pos, "%d ", a);
    int next = a + b;
    a = b;
    b = next;
}
-----------fibonacci of nth no-------------------------------------
  int n = atoi(in);
long long a = 0, b = 1, next;
if (n <= 0) {
    snprintf(out, sizeof(out), "Invalid input");
} else {
    for (int i = 1; i < n; i++) {
        next = a + b;
        a = b;
        b = next;
    }
    snprintf(out, sizeof(out), "Term %d = %lld", n, a);
}
----------------------------------------------------------------------
int n = atoi(in);
if (n < 0) {
    snprintf(out, sizeof(out), "Invalid input");
} else {
    long long fact = 1;
    for (int i = 2; i <= n; i++) {
        fact *= i;
    }
    snprintf(out, sizeof(out), "Factorial = %lld", fact);
}
----------------------------------------------------------------------
int len = strlen(in);
for (int i = 0; i < len; i++) {
    out[i] = in[len - 1 - i];
}
out[len] = '\0';
-----------------sum of digits----------------------------------------
long long n = llabs(atoll(in));
int sum = 0;
while (n > 0) {
    sum += n % 10;
    n /= 10;
}
snprintf(out, sizeof(out), "Sum of digits = %d", sum);
----------------------------------------------------------------------
----------------------------------------------------------------------
----------------------------------------------------------------------
