 // Why the angle brackets? Grader reasons.
 // Don't change this or you will be sad :(
#include <prqueue.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace std;
using namespace testing;

 
TEST(PRQueueCore, DefaultConstructor) {
    prqueue<int> pq;
    EXPECT_EQ(pq.size(), 0);
    EXPECT_EQ(pq.getRoot(), nullptr); 
}


TEST(PRQueueCore, SizeAndRoot) {
    prqueue<int> pq;
    pq.enqueue(5, 100);
    EXPECT_EQ(pq.size(), 1);
}


TEST(PRQueueCore, ClearQueue) {
    prqueue<int> pq;
    pq.enqueue(5, 100);
    pq.enqueue(3, 200);
    pq.enqueue(8, 300);
    
    pq.clear();
    EXPECT_EQ(pq.size(), 0);
    EXPECT_EQ(pq.getRoot(), nullptr);
}


TEST(PRQueueUsing, as_string) {
    prqueue<int> pq;
    pq.enqueue(10, 1);
    pq.enqueue(20, 2);
    string expected = "1 value: 10\n2 value: 20\n";
    EXPECT_EQ(expected, pq.as_string());
}


TEST(PRQueueUsing, Peek) {
    prqueue<int> pq;
    pq.enqueue(3, 1);
    EXPECT_EQ(pq.peek(), 3); 
}

TEST(PrQueueUsing, DequeueUntilEmpty) {
    prqueue<int> pq;
    pq.enqueue(30, 3);
    pq.enqueue(10, 1);
    pq.enqueue(20, 2);
    EXPECT_EQ(10, pq.dequeue());
    EXPECT_EQ(20, pq.dequeue());
    EXPECT_EQ(30, pq.dequeue());
    EXPECT_EQ(0, pq.size());
    EXPECT_EQ(int(), pq.dequeue()); 
}

TEST(PRQueueUsing, DequeueUpdatesTreeCorrectly) {
    prqueue<int> pq;
    pq.enqueue(200, 5);
    pq.enqueue(100, 3);
    pq.enqueue(300, 7);
    pq.enqueue(50, 1);

    EXPECT_EQ(pq.dequeue(), 50);
    EXPECT_EQ(pq.getRoot()->priority, 5);
    EXPECT_EQ(pq.size(), 3);
}

TEST(PRQueueUsing, Dequeue) {
    prqueue<int> pq;
    pq.enqueue(10, 1);
    pq.dequeue();

    EXPECT_EQ(pq.size(), 0);
    EXPECT_EQ(pq.getRoot(), nullptr);
}

TEST(PRQueueUsing, DequeueMaintainsTreeStructure) {
    prqueue<int> pq;
    pq.enqueue(30, 4);
    pq.enqueue(10, 1);
    pq.enqueue(20, 2);
    pq.enqueue(40, 5);
    pq.enqueue(25, 3);

    EXPECT_EQ(pq.dequeue(), 10);
    EXPECT_EQ(pq.getRoot()->priority, 4);
    EXPECT_EQ(pq.size(), 4);

    EXPECT_EQ(pq.dequeue(), 20);
    EXPECT_EQ(pq.dequeue(), 25);
    EXPECT_EQ(pq.dequeue(), 30);

    EXPECT_EQ(pq.size(), 1);
    EXPECT_EQ(pq.dequeue(), 40);

    EXPECT_EQ(pq.size(), 0);
    EXPECT_EQ(pq.getRoot(), nullptr);
}

TEST(PRQueueDuplicates, EnqueueWithDuplicates) {
    prqueue<string> pq;
    pq.enqueue("A", 2);
    pq.enqueue("B", 2); 
    pq.enqueue("C", 1);

    EXPECT_EQ("C", pq.peek());
    pq.dequeue();
    EXPECT_EQ("A", pq.peek()); 
}

TEST(PRQueueDuplicates, Enqueue) {
    prqueue<int> pq;
    pq.enqueue(1, 2);
    pq.enqueue(2, 2); 
    pq.enqueue(3, 2);

    EXPECT_EQ(1, pq.peek());
    EXPECT_EQ(pq.getRoot() -> value, 1);
    EXPECT_EQ(pq.getRoot() -> link -> value, 2);
}


TEST(PRQueueDuplicates, AsStringWithDuplicates) {
    prqueue<int> pq;
    pq.enqueue(10, 1);
    pq.enqueue(20, 1);
    pq.enqueue(30, 2);

    std::string expected = "1 value: 10\n1 value: 20\n2 value: 30\n";
    EXPECT_EQ(pq.as_string(), expected);
}


TEST(PRQueueDuplicates, DequeueWithDuplicates) {
    prqueue<int> pq;
    pq.enqueue(10, 1);
    pq.enqueue(20, 1);
    pq.enqueue(30, 2);

    EXPECT_EQ(pq.dequeue(), 10);
    EXPECT_TRUE(pq.getRoot() != nullptr);
    if (pq.getRoot()) {
        EXPECT_EQ(pq.getRoot()->priority, 1);
        EXPECT_EQ(pq.getRoot()->value, 20);
    }

    EXPECT_EQ(pq.dequeue(), 20);
    EXPECT_TRUE(pq.getRoot() != nullptr);
    if (pq.getRoot()) {
        EXPECT_EQ(pq.getRoot()->priority, 2);
        EXPECT_EQ(pq.getRoot()->value, 30);
    }

    EXPECT_EQ(pq.dequeue(), 30);
    EXPECT_EQ(pq.size(), 0);
    EXPECT_TRUE(pq.getRoot() == nullptr);
}

TEST(PRQueueCopying, CopyConstructor) {
    prqueue<int> pq;
    pq.enqueue(10, 1);
    pq.enqueue(20, 2);

    prqueue<int> pqCopy(pq);
    EXPECT_EQ(pqCopy.size(), pqCopy.size());
    EXPECT_TRUE(pqCopy == pq);
    pq.enqueue(3, 3);
    EXPECT_TRUE(pq != pqCopy);
}

TEST(PRQueueCopying, CopyConstructorDuplicates) {
    prqueue<int> original;
    original.enqueue(10, 1);
    original.enqueue(20, 1); 
    original.enqueue(30, 1); 
    original.enqueue(40, 2);

    prqueue<int> copy(original);

    EXPECT_EQ(copy.size(), 4);
    EXPECT_EQ(copy.as_string(), original.as_string());

    ASSERT_TRUE(copy.getRoot() != nullptr);
    EXPECT_EQ(copy.getRoot()->priority, 1);
    EXPECT_EQ(copy.getRoot()->value, 10);
    ASSERT_TRUE(copy.getRoot()->link != nullptr);
    EXPECT_EQ(copy.getRoot()->link->value, 20);
            
}


TEST(PRQueueCopying, AssignmentOperator) {
    prqueue<int> pq;
    pq.enqueue(10, 1);
    prqueue<int> pqAssign;
    pqAssign = pq;
    EXPECT_EQ(pqAssign.dequeue(), 10);
    EXPECT_EQ(pqAssign.size(), 0);
}

TEST(PRQueueCopying, AssignmentOperatorDuplicates) {
    prqueue<string> original;
    original.enqueue("A", 1);
    original.enqueue("B", 1);
    original.enqueue("C", 2);

    prqueue<string> copy;
    copy.enqueue("D", 3);
    copy = original;

    EXPECT_EQ(copy.size(), original.size());
    EXPECT_EQ(copy.as_string(), original.as_string());

    copy.enqueue("E", 3);
    EXPECT_EQ(copy.size(), 4);
    EXPECT_EQ(original.size(), 3);
    original.enqueue("F", 3);
    EXPECT_EQ(original.size(), 4);
    EXPECT_EQ(copy.size(), 4);
}

TEST(PRQueueEquality, EqualityOperator) {
    prqueue<int> pq1;
    pq1.enqueue(10, 1);
    pq1.enqueue(20, 2);

    prqueue<int> pq2;
    pq2.enqueue(10, 1);
    pq2.enqueue(20, 2);

    EXPECT_TRUE(pq1 == pq2);
}

TEST(PRQueueEquality, EqualityOperatorDuplicates) {
    prqueue<int> pq1;
    prqueue<int> pq2;

    pq1.enqueue(10, 1);
    pq1.enqueue(20, 1);

    pq2.enqueue(10, 1);
    pq2.enqueue(20, 1);

    EXPECT_TRUE(pq1 == pq2);

    pq2.clear();
    pq2.enqueue(20, 1);
    pq2.enqueue(10, 1);

    EXPECT_FALSE(pq1 == pq2);
}


TEST(PRQueueIterator, TreeTraversal) {
    prqueue<int> pq;

    pq.enqueue(50, 5);
    pq.enqueue(20, 2);  
    pq.enqueue(70, 7);  
    pq.enqueue(10, 1);  
    pq.enqueue(30, 3); 
    pq.enqueue(60, 6);  
    pq.enqueue(80, 8);  
    pq.begin();
    int value;
    int priority;
    string queueString;
    while (pq.next(value, priority)) {
        queueString += std::to_string(value) + " ";
    }

    EXPECT_EQ(queueString, "10 20 30 50 60 70 80 ");
}

TEST(PRQueueIterator, TraversalWithDuplicates) {
    prqueue<string> pq;
    pq.enqueue("A", 1);
    pq.enqueue("B", 1);
    pq.enqueue("C", 2);

    pq.begin();
    string value;
    int priority;

    EXPECT_TRUE(pq.next(value, priority));
    EXPECT_EQ(value, "A");
    EXPECT_EQ(priority, 1);

    EXPECT_TRUE(pq.next(value, priority));
    EXPECT_EQ(value, "B");
    EXPECT_EQ(priority, 1);

    EXPECT_TRUE(pq.next(value, priority));
    EXPECT_EQ(value, "C");
    EXPECT_EQ(priority, 2);

    EXPECT_FALSE(pq.next(value, priority));
}
