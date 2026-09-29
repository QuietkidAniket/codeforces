
## Breakdown of why PBFT requires heavy cryptography, how the algorithm functions, and the algorithmic proof of its $\mathcal{O}(N^2)$ complexity, structured directly as key points for clarity.

### 1. The "Why": The Need for Asymmetric Cryptography

* **The "He-Said, She-Said" Problem in Distributed Systems:** In a Byzantine (untrusted) environment, nodes can be malicious. If Node A uses a fast, shared-secret password (Symmetric Crypto like HMAC) to tell Node B, "Update the cache," Node B knows Node A sent it. However, if Node B tries to forward that message to Node C to prove Node A authorized the update, Node C cannot trust Node B. Because Node A and Node B share the same secret key, Node B could have easily forged the message.
* **The Asymmetric Solution (Non-Repudiation):** To solve this, PBFT uses Asymmetric Cryptography (Public/Private Key pairs like RSA or Ed25519). Node A signs the message with its unique private key. Node B can verify it, and critically, Node B can forward that exact signature to Node C. Node C checks it against Node A's public key and instantly knows Node B did not forge it.
* **The Trade-off:** While asymmetric cryptography solves the trust issue, the mathematical operations required to verify a public/private key signature are massively slower (taking microseconds) compared to symmetric HMACs (taking nanoseconds).

### 2. The "How": The Mechanics of PBFT

PBFT forces a cluster of nodes to agree on a single truth, even if some nodes are actively lying or offline. It does this through a highly redundant, multi-phase voting process. Imagine a cluster of generals trying to agree on a battle plan:

* **Phase 1: The Proposal (Pre-Prepare):** The Leader node receives a request from a client (e.g., "Write X to the database") and broadcasts a proposal to all Follower nodes: *"I propose we execute Write X."*
* **Phase 2: The Cross-Check (Prepare):** A Follower receives the proposal, verifies the Leader's signature, and then broadcasts its own signed message to **every other node in the entire network**: *"I saw the Leader's proposal, and I agree we should execute Write X."*
* **Phase 3: The Lock-In (Commit):** Once a node receives enough "Prepare" messages from its peers to be mathematically certain the majority agrees, it broadcasts one final signed message to **every other node**: *"I have confirmed the majority agrees, I am locking in my vote to execute Write X."*

### 3. The $\mathcal{O}(N^2)$ Algorithmic Proof

To understand why the network latency and CPU load explode, we can map the exact number of messages generated during this voting process. Let $N$ be the total number of nodes in the cluster.

* **The Prepare Phase Math:** During the "Prepare" phase, every single node must send a message to every other node to prove they agree.
* Node 1 sends a message to the other $N-1$ nodes.
* Node 2 sends a message to the other $N-1$ nodes.
* This happens for all $N$ nodes.
* Total messages for this phase = $N \times (N - 1)$.


* **The Commit Phase Math:** The exact same all-to-all broadcast happens again during the "Commit" phase.
* Total messages for this phase = $N \times (N - 1)$.


* **The Total Overhead:** The total number of inter-node messages required to agree on just one single cache update is $2N(N-1)$, which expands to $2N^2 - 2N$.
* **Big-O Simplification:** In algorithmic complexity, we drop the constants and the lower-order terms because, as $N$ grows large, the $N^2$ term dominates the scaling behavior. Therefore, the communication overhead scales at exactly $\mathcal{O}(N^2)$.
* **The Ultimate CPU Bottleneck:** It is not just the network handling $N^2$ messages. Because every single one of those $N^2$ messages is wrapped in heavy asymmetric cryptography, the CPUs across the cluster must execute $N^2$ complex, slow mathematical signature verifications for every single database operation.

This is exactly why your Z-BFT project replaces this with an Optimistic HMAC protocol. By assuming "absolute peace" by default, your architecture avoids the $\mathcal{O}(N^2)$ broadcast and the heavy asymmetric math entirely, acting more like $\mathcal{O}(N)$ until a malicious fault is actually detected.


## But what if more than 50% of the nodes do not agree with the leader maliciously? how does pbft survive such a situation?

The blunt answer is: **It doesn't.**

If more than 50% of the nodes in a PBFT network maliciously collude, the entire protocol fundamentally breaks. In fact, PBFT does not even need 50% of the network to turn malicious to fail; it breaks if even **33.3%** of the nodes are compromised.

Here is the breakdown of why PBFT has a strict mathematical breaking point and what happens when that limit is breached.

### The $3f + 1$ Rule (The 33% Limit)

PBFT is mathematically proven to survive only if the total number of nodes ($N$) satisfies the equation $N = 3f + 1$, where $f$ is the number of faulty or malicious nodes.

This means a PBFT network can only tolerate strictly **less than one-third** of its nodes being malicious. If you have 4 nodes, it can survive 1 malicious node. If you have 10 nodes, it can survive 3.

**Why such a low threshold?**
In a distributed system, an honest node cannot tell the difference between a node that is *maliciously ignoring* messages and a node that is just *offline due to network lag*.

* Imagine you have $N$ nodes.
* Assume $f$ nodes are malicious.
* Assume another $f$ nodes are honest but temporarily disconnected due to a network outage.
* The system must still be able to reach consensus using only the remaining nodes that are online and responding.
* For the honest nodes to outvote the malicious ones, the number of responding honest nodes ($N - 2f$) must be greater than the malicious nodes ($f$).
* Therefore, $N - 2f > f$, which simplifies to $N > 3f$.

### What Happens if Malicious Nodes Exceed 50%?

If a coordinated attacker takes over more than 50% of the nodes (often called a 51% attack or a Sybil attack), they effectively own the "truth" of the network. Here is exactly how they destroy the system:

* **Forging Consensus (Safety Failure):** Because the malicious nodes hold the absolute majority, they can effortlessly sail through the "Prepare" and "Commit" phases of PBFT. They can cryptographically sign and approve fake transactions (e.g., "Node A transfers $1,000,000 to Node B" or "Delete Cache X"). The remaining honest nodes will see a massive flood of mathematically valid signatures from the majority and will be forced to accept the malicious data as the official state.
* **Network Partitioning (The Split-Brain):** Malicious nodes can lie to different parts of the network. They can send "Vote A" to one honest node and "Vote B" to another. Because the malicious nodes control the majority of the votes, they can trick the honest nodes into locking into completely different, conflicting realities.
* **Censorship (Liveness Failure):** The malicious majority can simply refuse to acknowledge any proposals made by honest clients or honest leader nodes. The system completely halts because the honest nodes can never gather enough votes to push a legitimate update through.

### How Distributed Systems Prevent This

Because PBFT is entirely defenseless against a 50%+ attack, system architects have to prevent attackers from gaining that majority in the first place:

1. **Permissioned Networks:** In enterprise systems (like Hyperledger or your Z-BFT cluster), the network is closed. You only give node access to highly trusted, hardware-isolated servers. An attacker cannot simply "spin up" a thousand fake nodes to steal 51% of the voting power.
2. **Proof of Work/Stake:** In permissionless networks (like Bitcoin or Ethereum), anyone can join. To prevent someone from spinning up a million fake nodes to gain a 51% majority, the network forces nodes to burn real-world resources (electricity/computing power in PoW, or locked financial capital in PoS) to earn a vote.


## why do we even need to encrypt any data in in-memory databases? like who is going to spoof into our internal database ?

In-memory databases (like Redis, Memcached, or custom distributed state stores) store data in plaintext by default under the outdated assumption that the internal network perimeter is impenetrable. Modern security operates on a **Zero-Trust** model: *assume the internal network and the host environment are already compromised*.

Here is an analysis of who can access in-memory plaintext and how internal memory compromises occur:

### 1. The Compromised Microservice (Lateral Movement)

Perimeter firewalls only protect against direct external ingress. If an attacker exploits an application vulnerability (e.g., SQL injection, Remote Code Execution, or a malicious third-party dependency) in an adjacent service running on the same private VPC or Kubernetes cluster, they gain a footprint *inside* your trusted internal network. From there, unencrypted in-memory databases accept arbitrary queries or sniffing on internal ports without resistance.

### 2. Microarchitectural & Cache Side-Channel Attacks

In modern multi-tenant cloud environments (such as AWS, Azure, or shared university HPC clusters), multiple virtual machines and containers share physical CPU execution units, L1/L3 caches, and memory buses.

* **Cache Timing & Transient Execution:** Vulnerabilities like Spectre, Meltdown, Foreshadow, and cache-timing attacks exploit how CPUs prefetch and cache data. A malicious process running on a neighboring core on the same physical chip can measure memory access latency to deduce the cryptographic keys or plaintext session tokens resident in your memory cache.



### 3. Memory Dumps and Root/Host Access

Anyone with elevated privileges on the host node can extract plaintext memory contents without network authentication:

* **Linux Process Memory (`/proc/$PID/mem`):** A compromised host account or rogue insider can read the memory map of the running database process directly from the pseudo-filesystem or attach a debugger (`gdb`/`ptrace`) to dump the entire key-value space.
* **Core Dumps & Crash Artifacts:** If a node experiences an Out-Of-Memory (OOM) error or kernel crash, the operating system writes a memory core dump to disk. If that memory is unencrypted, sensitive session tokens, private keys, and customer data are written directly to persistent storage in plaintext.



### 4. Cold-Boot & Physical Hardware Probing

If physical access to a bare-metal server or edge rack is obtained, Dynamic RAM (DRAM) retains its electrical charge for seconds to minutes after power loss (longer if chilled with liquid nitrogen). Attackers can execute a **cold-boot attack**, physically extracting the RAM DIMMs or rebooting into a minimal OS to read the residual in-memory database state directly off the memory controllers.

### 5. Compliance & Regulatory Mandates

Enterprise compliance standards (such as PCI-DSS for payment systems, HIPAA for healthcare, and DoD Zero-Trust mandates) explicitly require **data-in-use and data-at-rest encryption** across the entire lifecycle. Storing session tokens or credentials in plaintext RAM fails these audits, regardless of how secure the external firewall claims to be.

---

**The Engineering Challenge:**
The vulnerability is not just that unencrypted RAM is exposed, but that naive implementations of software encryption (like standard 10-round AES on every read/write) introduce severe latency penalties and instruction stalls on high-throughput microsecond caches. This is why architectures like Z-BFT optimize the memory layout (via Arena Allocators) and scale hardware cryptographic rounds adaptively based on whether data is ephemeral or persistent.


## **How Module 1 Works (Gateway Ingress Layer)**

Module 1 acts as the perimeter rate-limiting firewall for distributed state systems.

* **The Problem:** Traditional API gateways use exact-state containers like `std::unordered_map` to track the request count of every incoming IP. Under volumetric Distributed Denial-of-Service (DDoS) attacks with millions of unique attacker IPs, these hash maps expand exponentially at $\mathcal{O}(N)$ memory complexity until the system runs Out-Of-Memory (OOM) and crashes.


* **The Workflow:** When an incoming IP string enters the gateway, it is passed through a parallel non-cryptographic hashing layer (e.g., seeded MurmurHash3). The hashes update a fixed-size probabilistic matrix called a **Count-Min Sketch** and immediately query the estimated request count. If the count exceeds the rate-limiting threshold ($\tau$), the packet is dropped; otherwise, it is allowed to pass to the consensus layer.



---

### **How the Count-Min Sketch Works in Layman's Terms**

Imagine you are a security guard tracking visitors entering a building.

* **The Traditional Method (Hash Map):** You maintain a physical notebook. Every time a visitor arrives, you write down their full name and add tally marks next to it. If 1,000,000 unique visitors arrive during a flood, you run out of notebook pages and crash.


* **The Count-Min Sketch Method (Fixed Grid):** Instead of a notebook, you use a fixed game board—a grid with a fixed number of rows (e.g., $d = 7$) and columns (e.g., $w = 2719$), where every box starts at $0$.



**1. Recording an IP (The Update Operation):**

* When visitor `192.168.1.1` arrives, you pass their IP into $d$ different hash formulas (one for each row).


* Each formula acts like a deterministic dice roll that outputs a column number for that row.


* You go to each row and increment the counter in that specific column by $+1$:


* Row 1: Dice rolls column 45 $\to$ Counter at $(1, 45)$ becomes $+1$
* Row 2: Dice rolls column 1120 $\to$ Counter at $(2, 1120)$ becomes $+1$
* ...
* Row 7: Dice rolls column 802 $\to$ Counter at $(7, 802)$ becomes $+1$



**2. Checking Request Frequency (The Min Query):**

* To check how many times `192.168.1.1` has visited, you check those exact same 7 boxes.


* **Why take the Minimum?** Because the grid is fixed, another visitor (e.g., `10.0.0.2`) might accidentally roll column 45 in Row 1 (a hash collision) and increment that same box. However, it is mathematically near-impossible for that other visitor to collide with `192.168.1.1` across *all 7 independent rows*.


* Collisions can only make a counter **larger**, never smaller. Therefore, taking the **minimum value** across all 7 boxes strips out the collision noise and gives you the most accurate estimated request count ($\hat{f}(x) \ge f(x)$).


* **The Memory Advantage:** Because the grid dimensions never change, the memory footprint remains strictly $\mathcal{O}(1)$ (under $5\text{ MB}$) whether you process 10 visitors or 100,000,000 visitors.



---

### **What We Are Benchmarking & The Evaluation Suite**

The objective is to empirically prove that the Count-Min Sketch provides infinite request tracking with a flat memory footprint and high processing speed.

**1. Algorithms Evaluated**

* **Standard `std::unordered_map` (Token Bucket):** The exact-accuracy baseline, evaluated to track the exact memory explosion point and system crash under load.


* **Probabilistic Count-Min Sketch:** Evaluated to prove memory invariance and calculate the corresponding False Positive Error Rate.


* *(Reference comparisons include LRU cache evictions and Bloom Filters)*.



**2. Load Profiles**

* **Low Load:** 10,000 unique IPs.


* **High Load (Botnet Simulation):** 100,000 unique IPs.


* **Saturation Load:** 1,000,000 unique IPs executed across concurrent threads.



**3. Target Metrics**

* **Peak Memory Allocation ($\text{VmRSS}$):** Tracked in megabytes (MB) to prove that the CM Sketch maintains a flat profile while `std::unordered_map` scales linearly to OOM.


* **Processing Speed ($\text{ops/sec}$):** Total rate-limiting decisions processed per second.


* **False Positive Rate:** The percentage of honest requests incorrectly flagged due to unavoidable hash collisions.



**4. Software Suite & Tools Used**

* **Compiler & Hardware Flags:** `g++-15` compiling with `-O3`, `-march=native`, and `-pthread`.


* **Workload Ingestion:** Pre-generated synthetic streams (Zipfian distribution for normal traffic, dense random IPs for DDoS) streamed directly via Linux RAM disks (`/dev/shm`) to eliminate disk I/O latency.


* **Telemetry Extraction:** High-resolution timers (`std::chrono::high_resolution_clock`) or Google Benchmark for execution throughput, direct Linux OS hooks (`/proc/self/status`) for VmRSS polling, and Valgrind (Massif) for heap fragmentation analysis.



## **How Module 2 Works (Optimistic Zero-Signature Consensus)**

Module 2 provides state machine replication across distributed nodes to keep cache data synchronized without sacrificing security.

* **The Problem:** Classical Practical Byzantine Fault Tolerance (PBFT) signs every inter-node voting message using asymmetric cryptography (e.g., Ed25519). Generating and verifying public/private key signatures takes $\approx 70\,\mu\text{s}$ per operation, and broadcasting these signatures across all peers scales at $\mathcal{O}(N^2)$, creating a severe throughput ceiling for microsecond-level cache synchronization.


* **The Optimistic Solution:** Most enterprise microservice environments operate in **peaceful conditions** 99.9% of the time. Module 2 implements a *gracefully degrading* consensus model:


* **Peace Mode ($\Sigma_{\text{peace}}$):** Nodes authenticate proposals using symmetric Hash-based Message Authentication Codes (HMAC-SHA256), which compute in $\approx 1\,\mu\text{s}$. The leader broadcasts a proposal vector containing fast HMACs tailored to each replica.


* **Fallback Mode ($\Sigma_{\text{fault}}$):** If an invalid HMAC, sequence discrepancy, or timeout is algorithmically detected by the *Byzantine Suspicion Function*, the cluster degrades to full $\mathcal{O}(N^2)$ Ed25519 asymmetric signatures to identify, isolate, and evict the malicious node before resuming fast-path operations.





---

### **Comparative Benchmarking Strategy**

The benchmarking harness isolates the cryptographic and network latency penalty across a 4-node cluster ($N = 3f + 1$, where $f = 1$ tolerable fault) deployed on the HPC subnet.

**1. Techniques Compared**

* **Static Ed25519 PBFT (Asymmetric Baseline):** Evaluates traditional PBFT where all messages are signed with public/private keys, establishing the absolute Byzantine security baseline and its maximum throughput ceiling.


* **Optimistic HMAC BFT (Proposed Z-BFT Module):** Evaluates the fast symmetric HMAC path during peace and quantifies the exact performance curve during a degradation event.


* **Crash Fault Tolerant (CFT) Protocols (Raft/Paxos Reference):** Evaluates non-Byzantine replication to establish the maximum possible network throughput baseline, showing how CFT completely breaks when a node intentionally injects corrupted data.



**2. Load Profiles & Failure Injection (Synthetic Payloads)**

* **Absolute Peace Profile:** 100,000 sequential state updates with $0$ Byzantine faults to measure the maximum sustained throughput and minimum latency of the symmetric HMAC fast-path.


* **Early Fault Profile:** A simulated Byzantine node (Node 3) injects a mutated HMAC at operation $cnt = 100$. This measures the immediate threshold trigger speed and the latency penalty of falling back to asymmetric signatures at startup.


* **Late Fault Profile:** The cluster operates in peace up to operation $cnt = 90,000$, after which a sleeper malicious node mutates payload data. This stress-tests the cluster's ability to halt state finality and initiate a view-change under high operational momentum.



**3. Target Telemetry & Metrics**

* **True Time-to-Finality (TTF):** The exact microsecond duration from when the leader proposes a 256-byte Key-Value update to when $\ge 2f + 1$ nodes commit the state.


* **Transactions Per Second (TPS):** Total state synchronizations finalized per second across the 4-node cluster.


* **Degradation Delay (Fallback Cost):** The exact microsecond penalty required to detect the suspicion event, broadcast asymmetric $\textsc{Suspect}$ view-change votes, and establish the new primary node.



**4. Testbed & Tooling Architecture**

* **Cluster Deployment:** 4 hardware-isolated Virtual Machines on the HPC local switch using bridged networking and raw socket communication (`<sys/socket.h>`) to capture authentic network I/O.


* **Clock Synchronization:** VM system clocks are locked with microsecond precision using `chrony` (PTP/NTP daemon) to ensure synchronized distributed timestamps.
* **Network & Execution Telemetry:** `tcpdump` and Wireshark capture packet transit times over the wire, while high-resolution C++ timers (`std::chrono`) bracket the cryptographic verification loops.



## **How Module 3 Works (Storage Engine & Cryptographic Acceleration)**

Module 3 secures data-at-rest in memory while eliminating the compute bottlenecks associated with static, monolithic cryptographic pipelines.

* **The Problem:** Standard in-memory key-value stores keep data in plaintext to maximize retrieval speeds, leaving memory vulnerable to cold-boot extraction, side-channel attacks, and host-level memory dumps. However, applying rigid, full 10-round AES encryption to all ingested data wastes massive CPU execution cycles on highly volatile, ephemeral data (such as 5-minute session tokens). Furthermore, default heap allocators induce memory fragmentation, causing Level 1 (L1) data cache and Translation Lookaside Buffer (TLB) misses that stall cryptographic instruction pipelines.


* **The Solution:** Module 3 couples a custom, hardware-aligned memory allocator with dynamic hardware encryption:


* **C++ Arena Allocator:** Pre-allocates a massive contiguous block of memory and advances a singular $\mathcal{O}(1)$ bump pointer padded to 64-byte boundaries. This aligns memory slabs directly with CPU L1 data cache lines, eliminating heap fragmentation and prefetching stalls.


* **TTL-Adaptive Hardware Cryptography:** Uses direct x86 compiler intrinsics (`<wmmintrin.h>`) to scale encryption rounds dynamically based on data Time-to-Live ($\tau$) against an ephemerality threshold ($\tau_e = 300\text{ s}$):


* **Ephemeral Branch ($\tau \le 300\text{ s}$):** Executes a truncated 4-round AES-NI loop (`3x _mm_aesenc_si128` + `1x _mm_aesenclast_si128`). This reclaims CPU cycles on short-lived records where the cryptanalytic window required to break the cipher vastly exceeds the data's actual lifespan.


* **Persistent Branch ($\tau > 300\text{ s}$):** Executes the standard 10-round AES-NI loop (`9x _mm_aesenc_si128` + `1x _mm_aesenclast_si128`) for long-term records.







---

### **How TTL-Adaptive AES-NI & Arena Allocation Work in Layman's Terms**

Imagine a high-security storage facility managing incoming packages.

* **The Cryptographic Round-Scaling Analogy:**
* **Standard Static Approach:** The security guard puts 10 heavy steel padlocks on every single box entering the warehouse, even if the box is a delivery note scheduled to be shredded in 3 minutes. Unlocking and relocking takes enormous time and creates a massive line at the door.


* **TTL-Adaptive Approach:** The guard checks the expiration tag on the box. If it is scheduled to self-destruct in under 5 minutes, they apply 4 heavy padlocks. It is impossible for an attacker to pick 4 industrial padlocks in 5 minutes, yet the guard processes the box in a fraction of the time. If the package is permanent archival data, they apply all 10 padlocks.




* **The Arena Allocator Analogy:**
* **Standard Heap Allocation:** Packages are thrown randomly into arbitrary, scattered drawers across different rooms (heap fragmentation). The guard constantly runs back and forth to find spaces, pausing the cryptographic hardware and causing delays (L1 cache and TLB misses).


* **Arena Allocator:** The facility builds a single, perfectly spaced conveyor belt where every box slot is exactly 64 bytes wide. New boxes are placed sequentially one after another using a simple advancing pointer ($\mathcal{O}(1)$). The CPU prefetcher continuously sweeps through data in uninterrupted sequential streams without pipeline stalls.





---

### **Comparative Benchmarking Strategy**

The benchmarking harness evaluates how hardware-level round scaling and contiguous memory alignment reclaim CPU execution ports while maintaining data confidentiality.

**1. Techniques Compared**

* **Static 10-Round AES-NI (Baseline):** Uniform 10-round AES-NI encryption across all payloads regardless of TTL.


* **TTL-Adaptive AES-NI (Proposed Z-BFT Module):** Dynamic branching between 4-round and 10-round AES-NI execution paths.


* **Standard Heap (`malloc`/`std::allocator`) vs. C++ Arena Allocator:** Quantifies the isolated throughput improvement from eliminating memory fragmentation and enforcing 64-byte alignment.



**2. Load Profiles (Synthetic 16-Byte Cryptographic Blocks)**

* **Ephemeral Bias Workload:** 90% transient blocks ($\tau \le 300\text{ s}$) and 10% persistent blocks ($\tau > 300\text{ s}$), simulating active session-token caching to evaluate maximum CPU cycle reclamation.


* **Balanced Load Workload:** 50% ephemeral and 50% persistent distribution.


* **Persistent Bias Workload:** 90% archival blocks ($\tau > 300\text{ s}$) and 10% ephemeral blocks, verifying that the adaptive branching introduces zero performance regression under heavy standard workloads.



**3. Target Telemetry & Metrics**

* **CPU Clock Cycles per Byte ($\text{CPB}$):** Calculated directly from hardware time-stamp counters using:



$$\text{CPB} = \frac{\Delta \text{Cycles}_{\text{total}}}{N_{\text{bytes}}}$$


* **Memory Arena Throughput:** Total gigabytes of data encrypted and committed to memory per second ($\text{GB/s}$ or ops/sec).


* **Microarchitectural Metrics:** L1 data cache load misses (`L1-dcache-load-misses`), data TLB load misses (`dTLB-load-misses`), and CPU instruction retirement rates.



**4. Testbed & Tooling Architecture**

* **Compilation & Intrinsics:** Compiled via `g++-15` with `-O3`, `-march=native`, `-pthread`, and `-maes` to directly access x86 AES-NI instructions without software library wrappers.


* **Cycle-Accurate Measurement:** Low-level execution bracketed with the `__rdtsc()` instruction (from `<x86intrin.h>`) to read the CPU time-stamp counter before and after block transformations.


* **Profiling Suite:** Linux `perf stat` captures hardware event registers (cache lines, pipeline stalls), while Intel VTune / AMD uProf inspects AES-NI execution port saturation and memory access patterns.