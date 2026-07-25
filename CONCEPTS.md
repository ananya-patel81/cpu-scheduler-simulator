# CPU Scheduler Simulator — Interview Prep Notes

Everything below is grounded in numbers this simulator actually produced
(`results/summary.csv` after running `scripts/run_tests.sh`) — not
hypothetical. Use these as concrete talking points, not just definitions.

---

## 1. Core definitions (know these cold)

| Term | Formula | Meaning |
|---|---|---|
| Arrival Time (AT) | given | when the process enters the ready queue |
| Burst Time (BT) | given | total CPU time the process needs |
| Completion Time (CT) | measured | when the process finishes |
| Turnaround Time (TAT) | `CT - AT` | total time from arrival to completion |
| Waiting Time (WT) | `TAT - BT` | time spent ready but not running |
| Response Time (RT) | `start_time - AT` | time until the process *first* gets the CPU (matters for interactivity; differs from WT for preemptive policies) |
| CPU Utilization | `busy_time / total_time` | % of the simulated timeline the CPU was doing useful work (idle gaps hurt this) |

Interviewers will often ask you to compute these by hand on a small
example — practice with `workloads/workload_light.csv` (5 processes) since
it's small enough to trace on paper before checking against the tool's
output.

---

## 2. The three policies, and what they trade off

### FCFS (First-Come, First-Served)
- **Non-preemptive.** Once a process starts, it runs to completion.
- Simplest possible policy: sort by arrival time, run in order.
- **Failure mode: the convoy effect.** A single long process at the front
  blocks every short process behind it, even though the short processes
  would finish much faster if run first.
- **Measured proof of this:** on `workload_heavy.csv` (one process with
  burst time 20, five processes with burst times 2–4 arriving shortly
  after), FCFS produces an **average waiting time of 19.0** — because
  every short process sits behind the 20-tick process. That's the number
  to quote if asked "have you seen the convoy effect in practice?"

### Round Robin (RR)
- **Preemptive**, time-sliced. Each process gets at most `quantum` ticks
  per turn, then is preempted and sent to the back of the ready queue.
- Fair by construction — no process waits longer than
  `(n-1) × quantum` once it's in the ready queue — which is why it's the
  default in real time-sharing OSes.
- **Quantum sensitivity is the key insight interviewers probe for.** Too
  small → CPU thrashes between processes (this simulator doesn't model
  context-switch overhead explicitly, but in a real OS more preemptions
  mean more overhead). Too large → it degenerates toward FCFS and you
  lose the fairness benefit.
- **Measured proof, same heavy workload:**
  - quantum=2: avg WT = **8.17**, avg TAT = 13.67, avg RT = 3.83
  - quantum=4: avg WT = **7.83** (best), avg TAT = 13.33, avg RT = 5.67
  - quantum=8: avg WT = **11.17** (worse again), avg TAT = 16.67, avg RT = 9.0

  This is a genuinely useful result to describe in an interview: it's
  **non-monotonic** — going from q=2 to q=4 improved average wait, but
  going further to q=8 made it worse. That's exactly the "sweet spot"
  behavior scheduling theory predicts, demonstrated with real numbers
  rather than asserted from a textbook.

### Priority Scheduling (non-preemptive, implemented here)
- When the CPU frees up, pick the ready process with the lowest priority
  value (0 = highest priority in this implementation).
- **Failure mode: starvation.** A low-priority process can wait
  indefinitely if higher-priority processes keep arriving. The standard
  fix is **aging** (gradually increasing the priority of processes that
  wait too long) — this simulator does *not* implement aging, which is a
  good, honest thing to mention if asked "what would you add?"
- **Measured result, heavy workload:** avg WT = 19.83 — *worse* than FCFS
  here. Why? Because the long process (P1) is the only one that has
  arrived at time 0 — priority can't help you pick a better process if
  no better process has arrived yet. This is a good nuance to raise
  proactively: **priority scheduling only helps when there's actually a
  choice available at each decision point.**
- **Measured result, mixed workload** (`workload_mixed.csv`, more staggered
  arrivals): avg WT = **9.625**, actually *beating* FCFS (11.5) and RR q=4
  (12.75) here — because with more processes already waiting when the CPU
  frees up, priority ordering has room to make a better choice. This is
  the contrast to draw if asked "does priority scheduling actually help?"
  — the answer is "it depends on arrival patterns," and you have numbers
  for both cases.

---

## 3. Code architecture — what to explain if asked to walk through the design

- **`Scheduler` is an abstract base class** (`virtual SchedulerResult run(...)`)
  implemented by `FCFSScheduler`, `RoundRobinScheduler`, `PriorityScheduler`.
  This is a simple strategy pattern: `main.cpp` doesn't care which policy
  it's running, it just calls `->run(workload)` on whichever `Scheduler*`
  it holds. If asked "why design it this way," the answer is: adding a new
  policy (e.g., SJF or Multilevel Feedback Queue) means writing one new
  class, not touching existing code — open/closed principle.
- **`Process` carries both static fields** (pid, arrival_time, burst_time,
  priority) **and fields computed during simulation** (remaining_time,
  start_time, completion_time, waiting_time, turnaround_time,
  response_time). Each scheduler takes a *copy* of the workload and fills
  in the computed fields — this avoids one policy's simulation run
  corrupting another's.
- **Round Robin's queue discipline** matters and is a common trip-up:
  when a process is preempted at the same tick a new process arrives,
  the standard convention (and what this simulator does) is to admit the
  new arrival to the ready queue *before* re-queuing the preempted
  process. Getting this wrong changes fairness in edge cases — worth
  explaining if asked to justify a specific line of code.
- **Idle time handling:** all three schedulers explicitly detect when the
  ready queue is empty (no process has arrived yet) and insert an `IDLE`
  block in the Gantt chart, fast-forwarding the clock to the next
  arrival. This is what makes CPU utilization <100% possible and is
  necessary for correctness on workloads with gaps between arrivals.

---

## 4. Likely interview questions and how to answer them from this project

- **"Walk me through what happens when two processes arrive at the same
  time under Round Robin."** → Point to the `admit_arrivals_up_to` tie-break
  (by pid) in `round_robin_scheduler.cpp`, and note it's a policy choice —
  a real OS might tie-break by process priority or PID/creation order.
- **"What's the difference between waiting time and response time, and
  why do they diverge under Round Robin but match under FCFS?"** → Under
  FCFS a process runs start-to-finish once picked, so WT and RT are
  identical. Under RR a process might be preempted and resumed multiple
  times, so RT (time to *first* run) can be much lower than WT (total
  time spent *not* running), which is exactly what the heavy-workload
  numbers show (RT=3.83–9.0 vs WT=7.83–11.17 depending on quantum).
- **"How would you extend this to preemptive priority scheduling or a
  Multilevel Feedback Queue?"** → Be honest: this implementation is
  non-preemptive priority only. Preemptive priority would require
  checking, on every new arrival, whether the new process has strictly
  higher priority than the one currently running, and interrupting it if
  so — structurally similar to how Round Robin already interrupts on a
  quantum expiry, just triggered by priority comparison instead of a timer.
- **"What would you add if you had another week?"** → Aging (to fix
  priority starvation), context-switch overhead modeling (a fixed cost
  charged on every preemption, which would make the RR quantum-size
  tradeoff even sharper), and Shortest Job First / Shortest Remaining
  Time for comparison.

---

## 5. How this connects to the actual role (systems/driver software)

This project demonstrates OS *fundamentals* — process states, scheduling
tradeoffs, preemption — which is explicitly listed as a required area in
the JD. Be upfront in an interview that this is a **user-space simulation
of scheduling policy logic**, not a kernel-level scheduler modification —
it doesn't touch real process control blocks, interrupts, or hardware
context-switching. If asked to go deeper (e.g., "how would this differ
inside an actual kernel scheduler?"), a fair answer is that a real
implementation would need to handle actual hardware interrupts, saved
CPU register state per context switch, and interaction with the memory
manager for process address spaces — none of which a user-space
simulator needs to model.
