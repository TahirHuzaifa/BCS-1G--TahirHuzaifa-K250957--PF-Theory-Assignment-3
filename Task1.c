#include <stdio.h>

double calculateRepayment(double loan, double rate, double installment,
                          double extraPayment, int year, int totalYears)
{
    // Base case: loan repaid or no years left
    if (loan <= 0 || year > totalYears) {
        return 0;
    }

    // Apply yearly interest
    loan = loan + (loan * rate / 100.0);

    // Total payment this year
    double yearlyPayment = installment + extraPayment;

    // Subtract installment + extra payment
    double remainingLoan = loan - yearlyPayment;
    if (remainingLoan < 0) remainingLoan = 0;

    printf("Year %d: Remaining loan = %.2f (Extra Payment = %.2f)\n",
            year, remainingLoan, extraPayment);

    // Recursive call → handle next year
    return yearlyPayment + calculateRepayment(remainingLoan, rate, installment,
                                              extraPayment, year + 1, totalYears);
}

int main() {
    double loan = 100000;
    double rate = 5;
    int years = 3;

    double installment = 30000;
    double extraPayment = 5000;  // Extra payment each year

    printf("Repayment Schedule (with extra payments):\n");
    double total = calculateRepayment(loan, rate, installment,
                                      extraPayment, 1, years);

    printf("\nTotal repayment = %.2f\n", total);

    return 0;
}
