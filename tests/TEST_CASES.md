# Test Cases - Group 12
At least 3 per module.
Task1: P, P>Q |- Q Valid; P>Q, Q |- P Invalid; P, !P |- Q premises unsatisfiable.
Feature1: P>Q,Q |- P counterexample P=0 Q=1; P,P>Q |- Q no counterexample; P|Q, !P |- Q valid.
Task2: A&B vs B&A equivalent; A&!A unsatisfiable repeat; A|!A tautology repeat.
Feature2: minterms 1,3,5,7 -> F=C; 0,1,2,3 -> F=!A; 5,7,13,15 -> F=B&D (4 vars).
Task3: HELLO a=5 b=8 -> RCLLA; RCLLA decrypt -> HELLO; a=2 invalid.
Feature3: RCLLA known HELLO finds a=5 b=8; 312 pairs tested; empty known word lists all.
Task4: 48,36,24 -> 12; 17,5 -> 1; 100,10,5 -> 5.
Feature4: 30,18 -> gcd6 x=-1 y=2; 7,5 -> gcd1; 48,36 -> gcd12.
App: menu options 1-4 sample inputs pass.
Tests_12.cpp: 24 automated checks, all pass.
