#include <iostream>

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
				// std::cout<<"FIRED 1";
				int coeffs[other.degree];
				
				for (int i = 0; i<degree; ++i) {
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				for (int i = degree; i<=other.degree; ++i) {
					coeffs[i] = other.expression[i];
				}
				
				return Polynomial(coeffs, other.degree);
			} else if (degree > other.degree) {
				// std::cout<<"FIRED 2";
				int coeffs[degree];
				
				for (int i = 0; i<other.degree; ++i) {

					std::cout<<"\n Degree : "<<i<<" ("<<expression[i]<<") + "<<other.expression[i]<<" = "<<expression[i] + other.expression[i]<<"\n";
					
					coeffs[i] = expression[i] + other.expression[i];
				}
				
				for (int i = other.degree; i<=degree; ++i) {
					std::cout<<"\n Degree : "<<i<<" ("<<expression[i]<<") + "<<other.expression[i]<<" = "<<expression[i] + other.expression[i]<<"\n";
					coeffs[i] = expression[i];
				}
				
				return Polynomial(coeffs, degree);
			} else {
				//std::cout<<"FIRED 3";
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
				
				for (int i = 0; i<degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				for (int i = degree; i<=other.degree; ++i) {
					coeffs[i] = other.expression[i];
				}
				
				return Polynomial(coeffs, other.degree);
			} else if (degree > other.degree) {
				int coeffs[degree];
				
				for (int i = 0; i<other.degree; ++i) {
					coeffs[i] = expression[i] - other.expression[i];
				}
				
				for (int i = other.degree; i<=degree; ++i) {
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
		}
		
		// Evaluate for x.
		Polynomial operator()(int input) {
		}
		
		// Print out polynomial in algebriac format.
		void show() {

			int i = degree;
			while(i >= 0) {
				int coeff = expression[i];
				if (coeff != 0) {
					if (i > 1) {
						if (coeff == 1) {
							std::cout << "x^" << i;
						} else if (coeff == -1) {
							std::cout << "-x^" << i;
						} else {
							std::cout << coeff << "x^" << i;
						}
					} else if (i == 1) {
						if (coeff == 1) {
							std::cout << "x";
						} else if (coeff == -1) {
							std::cout << "-x";
						} else {
							std::cout << coeff << "x";
						}
					} else if (i == 0) {
						std::cout << coeff;
						break;
					}

					for (i = i-1; i>=0; --i) {
						coeff = expression[i];
						if (coeff != 0) {
							std::cout<< " + ";
							break;
						}
					}
				}
			}
				
			
			std::cout<<std::endl;
		};
		
};

int main()
{
	Polynomial test1(3);
	Polynomial test2(1);
	Polynomial res = test1+test2;
	res.show();

	for (int i = 0; i<=res.degree; i++) {
		std::cout<< std::endl << i << " : " << res.expression[i];
	} 
    
    return 0;
}