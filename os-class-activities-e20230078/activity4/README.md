# Class Activity 4 — Shared File API

- **Student Name:** Khorn Victor
- **Student ID:** e20230078
- **Partner Name:** Pen Bunnaka
- **Partner Student ID:** e20230757
- **Server Machine Owner:** Khorn Victor
- **Server IP Address:** 192.168.71.175

---

## Task 1: C++ Before Mutex

![C++ before mutex](screenshots/cpp_before_mutex.png)

- Expected score after 20 total client requests: 20
- Actual score: 7
- What happened: The server handled multiple client requests concurrently without a mutex. A race condition could occur when multiple threads read and update the shared file at the same time, causing lost updates. The final score could be less than 20.
---

## Task 2: C++ After Mutex

![C++ after mutex](screenshots/cpp_after_mutex.png)

- Expected score after 20 total client requests: 20
- Actual score: 20
- What changed after adding mutex: A std::mutex and std::lock_guard<std::mutex> were added to protect the score update. Only one thread can execute the critical section at a time, preventing concurrent updates from being lost. The final score should be 20.
---

## Task 3: Java Before Synchronized

![Java before synchronized](screenshots/java_before_synchronized.png)

- Expected score after 20 total client requests: 20
- Actual score:2
- What happened: The Java server created a separate thread for each client but did not use synchronization. Multiple threads could read and update the shared file simultaneously, causing a race condition and potentially losing some updates.

---

## Task 4: Java After Synchronized

![Java after synchronized](screenshots/java_after_synchronized.png)

- Expected score after 20 total client requests: 20
- Actual score: 20
- What changed after adding synchronized: The updateScore() method was declared synchronized. This ensures that only one thread at a time can execute the method on the same server object, protecting the shared score update. The final score should be 20.

---

## Questions

1. Why should clients send requests to the server instead of writing the file directly?

Clients should send requests to the server because the server manages access to the shared file. This prevents multiple clients from modifying the file directly and helps maintain data consistency.

2. Why does the server still have a race condition before mutex or synchronized?

The server creates a separate thread for each client. Multiple threads can execute the score update operation at the same time, allowing them to read the same score and overwrite each other's updates.

3. In the C++ fixed version, what does std::lock_guard<std::mutex> protect?

It protects the critical section that reads, increments, and writes the shared score. It automatically locks the mutex when created and unlocks it when the function scope ends.

4. In the Java fixed version, what does synchronized protect?

The synchronized keyword protects the updateScore() method. It ensures that only one thread at a time can execute the synchronized method using the same object lock.

5. Why is the final score expected to be 20 when Student A sends 10 requests and Student B sends 10 requests?

Each client request increases the score by 1. Student A sends 10 requests and Student B sends 10 requests, so the expected final score is:

10 + 10 = 20

6. What could happen if two separate servers update the same file at the same time?

Both servers cou
ld read the same score and update the file independently, causing a race condition and lost updates. A mutex or synchronized method only protects threads within the same process. Separate servers need a shared locking mechanism or another coordination method to safely update the file.
---

## Reflection

_Compare the C++ and Java synchronization approaches. What did this activity teach you about protecting shared resources?_
