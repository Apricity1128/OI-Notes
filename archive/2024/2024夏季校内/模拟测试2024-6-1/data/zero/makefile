all : 1.ans 2.ans 3.ans 4.ans 5.ans 6.ans 7.ans 8.ans 9.ans 10.ans 11.ans 12.ans 13.ans 14.ans 15.ans 16.ans 17.ans 18.ans 19.ans 20.ans done

1.ans : 1.in std
	./std < 1.in > 1.ans

2.ans : 2.in std
	./std < 2.in > 2.ans
	
3.ans : 3.in std
	./std < 3.in > 3.ans
	
4.ans : 4.in std
	./std < 4.in > 4.ans
	
5.ans : 5.in std
	./std < 5.in > 5.ans
	
6.ans : 6.in std
	./std < 6.in > 6.ans
	
7.ans : 7.in std
	./std < 7.in > 7.ans
	
8.ans : 8.in std
	./std < 8.in > 8.ans
	
9.ans : 9.in std
	./std < 9.in > 9.ans
	
10.ans : 10.in std
	./std < 10.in > 10.ans

11.ans : 11.in std
	./std < 11.in > 11.ans

12.ans : 12.in std
	./std < 12.in > 12.ans
	
13.ans : 13.in std
	./std < 13.in > 13.ans
	
14.ans : 14.in std
	./std < 14.in > 14.ans
	
15.ans : 15.in std
	./std < 15.in > 15.ans
	
16.ans : 16.in std
	./std < 16.in > 16.ans
	
17.ans : 17.in std
	./std < 17.in > 17.ans
	
18.ans : 18.in std
	./std < 18.in > 18.ans
	
19.ans : 19.in std
	./std < 19.in > 19.ans
	
20.ans : 20.in std
	./std < 20.in > 20.ans

1.in : maker
	./maker > 1.in
	
2.in : maker
	./maker > 2.in
	
3.in : maker
	./maker > 3.in
	
4.in : maker
	./maker > 4.in
	
5.in : maker
	./maker > 5.in
	
6.in : maker
	./maker > 6.in
	
7.in : maker
	./maker > 7.in
	
8.in : maker
	./maker > 8.in
	
9.in : maker
	./maker > 9.in
	
10.in : maker
	./maker > 10.in

11.in : maker
	./maker > 11.in
	
12.in : maker
	./maker > 12.in
	
13.in : maker
	./maker > 13.in
	
14.in : maker
	./maker > 14.in
	
15.in : maker
	./maker > 15.in
	
16.in : maker
	./maker > 16.in
	
17.in : maker
	./maker > 17.in
	
18.in : maker
	./maker > 18.in
	
19.in : maker
	./maker > 19.in
	
20.in : maker
	./maker > 20.in

clean:
	rm -f 1.ans 2.ans 3.ans 4.ans 5.ans 6.ans 7.ans 8.ans 9.ans 10.ans 1.in 2.in 3.in 4.in 5.in 6.in 7.in 8.in 9.in 10.in maker std
	rm -f 11.ans 12.ans 13.ans 14.ans 15.ans 16.ans 17.ans 18.ans 19.ans 20.ans 11.in 12.in 13.in 14.in 15.in 16.in 17.in 18.in 19.in 20.in maker std

done: 1.ans 2.ans 3.ans 4.ans 5.ans 6.ans 7.ans 8.ans 9.ans 10.ans 1.in 2.in 3.in 4.in 5.in 6.in 7.in 8.in 9.in 10.in 11.ans 12.ans 13.ans 14.ans 15.ans 16.ans 17.ans 18.ans 19.ans 20.ans 11.in 12.in 13.in 14.in 15.in 16.in 17.in 18.in 19.in 20.in 
	rm -f maker std

maker : maker.cpp
	g++ maker.cpp -o maker -O2

std : std.cpp
	g++ std.cpp -o std -O2
