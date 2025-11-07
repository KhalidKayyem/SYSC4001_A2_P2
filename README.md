SYSC4001 A2 P2 — Kayyem (101277502), Mbaye (101302394)

Build:
  ./build.sh

Run:
  ./proc1_101277502_101302394

What it does:
  - fork + exec: parent starts child as a different program.
  - P1 prints only multiples of 'multiple' (3) with cycle count.
  - P2 decrements and reacts to shared counter after it exceeds 100.
  - Shared memory: {multiple, counter, start_flag, done}.
  - Both finish when shared counter > 500 or P2's d < -500.
  - Access to shared memory protected with SysV semaphore.