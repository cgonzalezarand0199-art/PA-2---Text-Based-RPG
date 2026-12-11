1. The [] trap. indexOf uses count and at. Say someone changed it to return index_[name];.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to index_.
- Would silently insert the missing name into index_ with a default-constructed value (0) instead of recognizing that the person does not exist.  

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about addEdge and
   BFS.
- My programs print's for Kai and Nia: Kai -> Luz -> Milo -> Nia and the other path is Kai -> jade -> Milo -> Nia. Both paths have three friendships. 'addEdge' places new neighbor at the front of the adjacency list

3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.
- degreesOfSeparation uses BFS because BFS explores level-by-level guaranteeing that the first time it reaches that target person it has found a path with the minimum number of edges.

4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation?
   Your load looks up two names in index for every FRIENDS line. With P people and F friend-
   ships, what is the Big O of load on average? What would it be if every name landed in the
   same bucket? 
- One call to degreesOfSeparation is O(V + E). On average is O(P + F) and in the worst case load is O(F * P). 

5. Double pointers. adj is a Node<int>**. In PA2, choices was a Scene<T>**. What is
   the same about them, and what is different? Why is adj sized to capacity and not to the
   number of friendships?
- In PA2, choices_ was a Scene<T>** and in PA3 adj_ is a Node<int>**. Which both are allocated arrays of pointers. But choices_ stores pointers to child Scene while adj_ stores pointers to first Node<int>. SO each scene in PA2 allocates a number of choice slots base on numChoices_ While in PA3 adj_ is an array that has one slot for possible vertex in which is sized capacity_.

6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?
- My netWork contains fictional students, athletes, and security workers. As instructed its has 15 people, 15 friendships and two separate friend groups. The program showed that Cristito and Luna are four degrees apart it also suggested Draco as a friend for Herry since they both have Hermione and Ron as Friends. Didn't expect to find a four-degree path between Cristito and Luna as they do different activities.