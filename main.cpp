#include <iostream>

using namespace std;

class Polynomial {
	public:
	
		/* MEMBERS */
		int *expression;
		int degree;
	
		/* CONSTRUCTORS */	
		// Parameterized Degree Constructor
		Polynomial(int maxDegree) {
			degree = maxDegree;
			expression = new int[maxDegree+1];
			for (int i = 0; i<=maxDegree; ++i) { expression[i] = 2; }
		};
	
		// Array Initialization Constructor
		Polynomial(int coefArray[], int maxDegree) {
			degree = maxDegree;
			expression = new int[maxDegree+1];
			for (int i = 0; i<=maxDegree; ++i) { expression[i] = coefArray[i]; }
		};
	
		// Deep Copy
		Polynomial(const Polynomial &other) {
			degree = other.degree;
			expression = new int[degree+1];
			for (int i = 0; i<=degree; ++i) { expression[i] = other.expression[i]; }
		};
		
		/* DESTRUCTOR */
		~Polynomial() {
			delete[] expression;
		};
	
		/* OPERATOR OVERLOADS */
		// Assignment
		Polynomial operator=(const Polynomial &other) {
			if (&other == this) { return *this; }
			delete[] expression;
			degree = other.degree;
			expression = new int[other.degree + 1];
			for (int i = 0; i <= degree; ++i) { expression[i] = other.expression[i]; }
			return *this;
		}

		// Addition
		Polynomial operator+(const Polynomial &other) {
			// If both polynomials have different degrees, we can operate on all coefficents between the two polynomials to the lowest degree,
			// then we can assign the rest of the coefficents of the highest degree.

			// Get max degree
			if (other.degree > degree) { 
				int coeffs[other.degree+1];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				for (int i = degree+1; i<=other.degree; ++i) {
					coeffs[i] = other.expression[i];
				}
				
				return Polynomial(coeffs, other.degree);
			} else if (degree > other.degree) {
				// cout<<"FIRED 2";
				int coeffs[degree+1];
				
				for (int i = 0; i<=other.degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				for (int i = other.degree+1; i<=degree; ++i) {
					coeffs[i] = expression[i];
				}
				
				return Polynomial(coeffs, degree);
			} else {
				//cout<<"FIRED 3";
				int coeffs[degree+1];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				return Polynomial(coeffs, degree);
			}
			
		};
		
		// Subtraction
		Polynomial operator-(const Polynomial &other) {
			// If both polynomials have different degrees, we can operate on all coefficents between the two polynomials to the lowest degree,
			// then we can assign the rest of the coefficents of the highest degree.

			// Get max degree
			if (other.degree > degree) {
				int coeffs[other.degree+1];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				for (int i = degree+1; i<=other.degree; ++i) {
					coeffs[i] = other.expression[i];
				}
				
				return Polynomial(coeffs, other.degree);
			} else if (degree > other.degree) {
				int coeffs[degree+1];
				
				for (int i = 0; i<=other.degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				for (int i = other.degree+1; i<=degree; ++i) {
					coeffs[i] = expression[i];
				}
				
				return Polynomial(coeffs, degree);
			} else {
				int coeffs[degree+1];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				return Polynomial(coeffs, degree);
			}
			
		};
		
		// Multiplication
		Polynomial operator*(const Polynomial &other) {
			int prodDegree = other.degree+degree;
			int coeffs[prodDegree+1];
			for (int i = 0; i<=prodDegree; ++i) { coeffs[i] = 0; } // Zero out the buffer

			for (int multer = 0; multer<=other.degree; ++multer) {
				int operand1 = other.expression[multer];
				if (operand1 != 0) {
					for (int mult = 0; mult<=degree; ++mult) {
						int operand2 = expression[mult];
						if (operand2 != 0) {
							coeffs[multer+mult] = coeffs[multer+mult] + operand1*operand2;
						}
					}
				}
			}

			return Polynomial(coeffs, prodDegree);
		};
		
		// Evaluation.
	    int operator()(int input) {
			int answer = expression[0];
			int powed = 1;
			for (int i = 1; i <= degree; ++i) {
				powed *= input;
				answer += expression[i] * powed;
			}
			return answer;
		};
		
		// Print out polynomial in algebriac format.
		void show() {
			int i = degree;
			if (i == 0) { cout<<expression[0]<<'\n'; return; } // If the degree is zero, it is only the constant.

			int isZero = 0;
			while(i >= 0) {
				int coeff = expression[i];
				if (coeff != 0) {
					isZero = 1; // Verifies that the polynomial isn't fully zero'd.

					// For the two conditions that continue the loop, they check to see if the coefficent is any variant of 1. If it is, we simplify it's
					// representation by excluding it in the stream.
					if (i > 1) {
						if (coeff == 1) {
							cout << "x^" << i;
						} else {
							cout << coeff << "x^" << i;
						}
					} else if (i == 1) {
						if (coeff == 1) {
							cout << "x";
						} else {
							cout << coeff << "x";
						}
					} else if (i == 0) {
						cout << coeff;
						break;
					}
				}
				for (i = i-1; i>=0; --i) { // Find the nearest coefficent that isn't zero, add a plus sign into the stream, and jump to the index. 
					coeff = expression[i];
					if (coeff > 0) {
						cout<< " + ";
						break;
					} else if (coeff < 0) {
						cout<< " - ";
						break;
					}
				}
			}

			if (isZero == 0) {
				cout<<"0";
			} 
				
			
			cout<<'\n';
		};
		
};

int main()
{
	// Initialization with ints
	Polynomial test0(0);
	Polynomial test1(2);
	Polynomial test2(2);
	Polynomial test5(1);
	
	//test1.show();
	//test2.show();
	
	// Custom coefficents
	int coeffs[3] = {3, 0, 6}; 
	Polynomial test3(coeffs, 2); 
	
	//test3.show();
	
	// Addition
	Polynomial sum = test2+test1;
	//sum.show();
	
	// Addition with custom coefficents
	Polynomial customSum = test2+test3;
	//customSum.show();
	
	// Subtraction
	Polynomial diff = test2-test1;
	//diff.show();
	
	// Subtraction with custom coefficents
	Polynomial customDiff = test2-test3;
	//customDiff.show();
	
	// Multiplication
	Polynomial prod = test2*test1;
	//prod.show();
	
	// Multiplication with custom coefficents
	Polynomial customProd = test2*test3;
	//customProd.show();

	// Assignment
	Polynomial assigned = customProd;
	assigned.show();
	customProd.show();
	test0.show();
	test5.show();
	(test0 + test5).show();
	(test0 - test5).show();
	(test0 * test5 * test5).show();	

	// Evaluation
	//cout<<sum(2)<<'\n';
	//cout<<customSum(2)<<endl;

	return 0;
}