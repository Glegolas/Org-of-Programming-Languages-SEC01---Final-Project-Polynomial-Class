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
			expression = new int[maxDegree];
			for (int i = 0; i<=maxDegree; ++i) { expression[i] = 2; }
		};
	
		// Array Initialization Constructor
		Polynomial(int coefArray[], int maxDegree) {
			degree = maxDegree;
			expression = new int[maxDegree];
			for (int i = 0; i<=maxDegree; ++i) { expression[i] = coefArray[i]; }
		};
	
		// Deep Copy
		Polynomial(const Polynomial &other) {
			degree = other.degree;
			expression = new int[degree];
			for (int i = 0; i<=degree; ++i) { expression[i] = other.expression[i]; }
		};
		
		/* DESTRUCTOR */
		~Polynomial() {
			delete[] expression;
		};
	
		/* OPERATOR OVERLOADS */
		Polynomial operator+(const Polynomial &other) {
			
			// Get max degree
			if (other.degree > degree) {
				// cout<<"FIRED 1";
				int coeffs[other.degree];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				for (int i = degree+1; i<=other.degree; ++i) {
					coeffs[i] = other.expression[i];
				}
				
				return Polynomial(coeffs, other.degree);
			} else if (degree > other.degree) {
				// cout<<"FIRED 2";
				int coeffs[degree];
				
				for (int i = 0; i<=other.degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				for (int i = other.degree+1; i<=degree; ++i) {
					coeffs[i] = expression[i];
				}
				
				return Polynomial(coeffs, degree);
			} else {
				//cout<<"FIRED 3";
				int coeffs[degree];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				return Polynomial(coeffs, degree);
			}
			
		};
		
		Polynomial operator-(const Polynomial &other) {
			
			// Get max degree
			if (other.degree > degree) {
				int coeffs[other.degree];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				for (int i = degree+1; i<=other.degree; ++i) {
					coeffs[i] = other.expression[i];
				}
				
				return Polynomial(coeffs, other.degree);
			} else if (degree > other.degree) {
				int coeffs[degree];
				
				for (int i = 0; i<=other.degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				for (int i = other.degree+1; i<=degree; ++i) {
					coeffs[i] = expression[i];
				}
				
				return Polynomial(coeffs, degree);
			} else {
				int coeffs[degree];
				
				for (int i = 0; i<=degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				return Polynomial(coeffs, degree);
			}
			
		};
		
		// Multiplication
		Polynomial operator*(const Polynomial &other) {
			int prodDegree = other.degree+degree;
			int coeffs[prodDegree];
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
		
		// Evaluate for x.
	    int operator()(int input) {
			if (input == 0) {return expression[0];} // If the input is zero, we return the constant.
			int answer = 0;
			for (int i = 0; i<degree; ++i) {
				int coeff = expression[i];
				if (coeff != 0) {	
					int powed = input;
					for (int step = 0; step<i; ++step) { powed *= input; } // Evaluate exponential multiplication
					answer = answer+powed*coeff;
				}
			}
                
            answer+=expression[0]; // Add constant
			return answer;
		};
		
		// Print out polynomial in algebriac format.
		void show() {

			int i = degree;
			while(i >= 0) {
				int coeff = expression[i];
				if (coeff != 0) {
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

					for (i = i-1; i>=0; --i) {
						coeff = expression[i];
						if (coeff != 0) {
							cout<< " + ";
							break;
						}
					}
				}
			}
				
			
			cout<<'\n';
		};
		
};

int main()
{
	// Initialization with ints
	Polynomial test1(2);
	Polynomial test2(2);
	
	test1.show();
	test2.show();
	
	// Custom coefficents 
	Polynomial test3(new int[3]{3, 0, 6}, 2); 
	
	test3.show();
	
	// Addition
	Polynomial sum = test2+test1;
	sum.show();
	
	// Addition with custom coefficents
	Polynomial customSum = test2+test3;
	customSum.show();
	
	// Subtraction
	Polynomial diff = test2-test1;
	diff.show();
	
	// Subtraction with custom coefficents
	Polynomial customDiff = test2-test3;
	customDiff.show();
	
	// Multiplication
	Polynomial prod = test2*test1;
	prod.show();
	
	// Multiplication with custom coefficents
	Polynomial customProd = test2*test3;
	customProd.show();

	// Evaluation
	cout<<sum(2)<<'\n';
	cout<<customSum(2)<<endl;

	return 0;
}