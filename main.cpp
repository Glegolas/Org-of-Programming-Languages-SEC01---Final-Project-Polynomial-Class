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
		Polynomial& operator=(const Polynomial &other) {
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
					coeffs[i] = -other.expression[i];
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

					if (coeff < 0 && i != degree) { 
						// Set every negative co-efficent to its absolute value if it isnt the coefficent of the highest degree.
						// This is to support the following syntax: "-4x + -4x -> -4x - 4x"
						coeff *= -1;
					}

					// For the two conditions that continue the loop, they check to see if the coefficent is any variant of 1. If it is, we simplify it's
					// representation by excluding it in the stream.
					if (i > 1) {
						if (coeff == 1) {
							cout << "x^" << i;
						} else if (coeff == -1) {
							cout << "-x^" << i;
						} else {
							cout << coeff << "x^" << i;
						}
					} else if (i == 1) {
						if (coeff == 1) {
							cout << "x";
						} else if (coeff == -1) {
							cout << "-x";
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
				
		};
		
};

int main()
{
	// Initialization
	Polynomial test0(0);
	cout<< "Initialization (only constant): \n";
	test0.show();
	cout<<'\n';

	cout<< "Initialization (2nd degree): \n";
	Polynomial test1(2);
	Polynomial test2(2);
	test2.show();
	cout<<'\n';
	cout<<'\n';

	cout<< "Initialization (1st degree): \n";
	Polynomial test5(1);
	test5.show();
	cout<<'\n';
	cout<<'\n';

	cout<< "Initialization (deepcopy): \n";
	Polynomial deepcopy(test5);
	deepcopy.show();
	cout<<'\n';
	cout<<'\n';
	
	// Custom coefficents
	int coeffs[4] = {3, 0, 6, 1}; 

	cout<< "Initialization (3rd degree and custom coefficents): \n";
	Polynomial test3(coeffs, 3); 
	test3.show();
	cout<<'\n';
	cout<<'\n';
	
	// Addition
	cout << "Addition: \n";
	Polynomial sum = test2+test1;
	test2.show();
	cout << " + ";
	test1.show();
	cout << " = ";
	sum.show();
	cout<<'\n';
	cout<<'\n';
	
	// Addition with custom coefficents
	Polynomial customSum = test2+test3;
	
	// Subtraction
	cout << "Subtraction: \n";
	Polynomial diff = test2-test3;
	test2.show();
	cout << " - ";
	test3.show();
	cout << " = ";
	diff.show();
	cout<<'\n';
	cout<<'\n';
	
	// Subtraction with custom coefficents
	Polynomial customDiff = test2-test3;
	
	// Multiplication
	cout << "Multiplication: \n";
	Polynomial customProd = test2*test3;
	cout << "(";
	test2.show();
	cout << ")";
	cout << " * ";
	cout << "(";
	test3.show();
	cout << ")";
	cout << " = ";
	customProd.show();
	cout<<"\n";
	cout<<'\n';

	// Assignment
	cout << "Assigning variable to product. ";
	Polynomial assigned = customProd;
	assigned.show();
	cout<<'\n';
	cout<<'\n';

	return 0;
}
