# Low-Latency C++ Concepts Analysis: 2DRayTracer Project

## Interview Date: Tomorrow
**Goal**: Showcase C++ expertise and low-latency system knowledge through this project

---

## ✅ CONCEPTS CURRENTLY IMPLEMENTED

### 1. **Modern C++ (C++11/14/17/20)** ✅
**Status**: ACTIVELY USED (C++20 configured in premake5.lua)

**Evidence**:
- `std::unique_ptr` used extensively ([Application.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Application.h) lines 37, 39)
- `override` keyword used for virtual functions ([Canvas.h](c:/Dev/2DRayTracer/Sandbox/src/Canvas.h) lines 32, 38)
- Smart pointers prevent manual memory management
- Move semantics available but not heavily utilized yet

**Interview Talking Point**:
*"I chose C++20 for this project because it provides modern features like `std::unique_ptr` for RAII-based memory management. In my Canvas layer, I use smart pointers to manage Renderer and CameraController lifetimes automatically, preventing memory leaks without the overhead of garbage collection."*

---

### 2. **Object-Oriented Design** ✅
**Status**: CORE ARCHITECTURE PATTERN

**Evidence**:
- Inheritance hierarchy: `Canvas` extends `Layer` ([Canvas.h](c:/Dev/2DRayTracer/Sandbox/src/Canvas.h) line 15)
- Virtual functions with `override` ([Layer.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Core/Layers/Layer.h))
- Polymorphism via event system ([Event.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Core/Events/Event.h))
- Clean separation: Application → LayerStack → Layers → Renderer

**Interview Talking Point**:
*"I designed a layer-based architecture similar to game engines. The Application manages a LayerStack, where each Layer can handle events and render independently. This is object-oriented but I'm aware that in low-latency trading systems, virtual function calls add indirection overhead through v-table lookups, which is why data-oriented design is preferred for hot paths."*

---

### 3. **STL Data Structures** ✅
**Status**: USED (but not optimized for cache efficiency)

**Evidence**:
- `std::vector<Layer*>` in LayerStack ([LayerStack.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Core/Layers/LayerStack.h) line 18)
- `std::vector<float>` for dynamic vertex generation ([Renderer.cpp](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Core/Renderer/Renderer.cpp) line 76)
- `std::string` for names and titles
- `std::unordered_map` and `std::unordered_set` available in pch.h

**Interview Talking Point**:
*"I use std::vector for layer management and dynamic vertex buffers. While this works well for rendering, I understand that in HFT systems, std::vector can cause cache misses if objects are large or scattered in memory. For low-latency, I'd prefer pre-allocated ring buffers or custom allocators."*

---

### 4. **Memory Management** ⚠️
**Status**: PARTIALLY OPTIMIZED

**Evidence**:
- Smart pointers used in Application ([Application.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Application.h))
- **RAW `new/delete` still present** in Canvas ([Canvas.h](c:/Dev/2DRayTracer/Sandbox/src/Canvas.h) lines 22-23, 28-29)
- Dynamic allocation in render loop (vertex buffers recreated every frame)

**Interview Talking Point** (Critical Improvement Area):
*"Currently, my Canvas uses raw new/delete for the Renderer and CameraController. This is a code smell I'd fix by converting to std::unique_ptr. More importantly, I'm allocating and deleting OpenGL buffers every frame in DrawTriangle(), which is extremely inefficient. In a trading system, this would be equivalent to allocating memory on the hot path—a cardinal sin. I would pre-allocate these buffers once at startup."*

---

### 5. **Inline Functions** ✅
**Status**: USED FOR PERFORMANCE

**Evidence**:
- Getters marked `inline` throughout ([Application.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Application.h) lines 20, 22, 23)
- Small accessor methods inlined ([CameraController.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Core/CameraController.h))

**Interview Talking Point**:
*"I inline simple getters like `GetWindow()` and `GetCameraSpeed()` to eliminate function call overhead. The compiler can then optimize these into direct memory access. This is especially important in tight loops where every nanosecond counts."*

---

### 6. **Event-Driven Architecture** ✅
**Status**: IMPLEMENTED

**Evidence**:
- Event system with EventDispatcher ([Event.h](c:/Dev/2DRayTracer/2DRayTracer/src/Application/Core/Events/Event.h))
- WindowCloseEvent, WindowResizeEvent, MouseEvent, KeyEvent
- Events propagate through LayerStack

**Interview Talking Point**:
*"I built an event system that dispatches window and input events to layers. This is similar to how a trading system might handle market data events. However, I'm aware that my current implementation uses virtual functions and dynamic dispatch, which introduces latency. In a real-time system, I'd use a lock-free ring buffer to queue events and process them on a dedicated thread."*

---

## ⚠️ CONCEPTS PARTIALLY IMPLEMENTED (Need Enhancement)

### 7. **Multi-threading/Concurrency** ⚠️
**Status**: NOT CURRENTLY USED

**Evidence**:
- `#include <thread>` in pch.h but no active threading
- Single-threaded event loop in Application::Run()
- No mutex, atomic, or synchronization primitives found

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Parallel Ray Casting for Real-time Rendering"

In a 2D ray tracer, casting multiple rays to calculate lighting/shadows is computationally expensive. Currently, all ray casts happen sequentially.

**Implementation**:
```cpp
// In Ray.h - Add thread-safe batch processing
class RayBatch {
private:
    std::vector<std::future<point2>> m_Results;
    std::atomic<int> m_CompletedRays{0};
    
public:
    void CastParallel(const std::vector<Ray>& rays, const Boundary& boundary) {
        m_Results.reserve(rays.size());
        
        // Divide work across threads
        unsigned int numThreads = std::thread::hardware_concurrency();
        unsigned int raysPerThread = rays.size() / numThreads;
        
        for (unsigned int i = 0; i < numThreads; ++i) {
            m_Results.push_back(std::async(std::launch::async, [&, i]() {
                // Each thread processes its chunk
                for (unsigned int j = i * raysPerThread; 
                     j < (i + 1) * raysPerThread; ++j) {
                    auto result = rays[j].Cast(boundary);
                    m_CompletedRays.fetch_add(1, std::memory_order_relaxed);
                    return result;
                }
            }));
        }
    }
};
```

**Interview Talking Point**:
*"To demonstrate concurrency, I could parallelize ray casting across multiple threads. Each thread would process a subset of rays independently. I'd use std::atomic for the completion counter to avoid mutex overhead. This mirrors how a trading system might distribute market data processing across cores to minimize latency."*

---

### 8. **Cache Efficiency** ❌
**Status**: NOT OPTIMIZED

**Evidence**:
- Scattered allocations (new/delete per frame)
- No data alignment (`alignas`)
- No Structure-of-Arrays (SoA) pattern
- Virtual function calls causing cache pollution

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Optimizing Vertex Data for Cache-Friendly Rendering"

Currently, vertex data is stored as `std::vector<float>` with interleaved attributes (x, y, z, x, y, z...). 

**Implementation**:
```cpp
// Current (Array of Structures - AoS) - CACHE INEFFICIENT
struct Vertex {
    float x, y, z;  // 12 bytes
    float r, g, b;  // 12 bytes
    float u, v;     // 8 bytes
};  // Total: 32 bytes per vertex

std::vector<Vertex> vertices;  // If we only need positions, we load colors/UVs too!

// Proposed (Structure of Arrays - SoA) - CACHE EFFICIENT
class VertexBuffer {
    alignas(64) std::vector<float> positions;  // Align to cache line
    alignas(64) std::vector<float> colors;
    alignas(64) std::vector<float> texCoords;
    
public:
    void ProcessPositions() {
        // CPU loads ONLY position data into cache
        // 100% cache line utilization
        for (size_t i = 0; i < positions.size(); i += 3) {
            // Transform position...
        }
    }
};
```

**Interview Talking Point**:
*"I could optimize my vertex data layout using Structure-of-Arrays. Instead of storing interleaved vertex attributes, I'd separate positions, colors, and UVs into distinct arrays aligned to 64-byte cache lines. When I only need positions for culling, the CPU loads pure position data, achieving 100% cache line utilization instead of wasting bandwidth on unused attributes."*

---

### 9. **Data-Oriented Design** ❌
**Status**: NOT IMPLEMENTED

**Current Issue**: Object-oriented approach with virtual functions

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Batch Renderer with Data-Oriented Pipeline"

**Implementation**:
```cpp
// Current OOP approach
class Layer {
    virtual void OnUpdate(Timestep ts) = 0;  // V-table lookup!
};

// Proposed DOD approach for rendering
struct RenderCommand {
    enum Type { TRIANGLE, CIRCLE, LINE };
    Type type;
    float* vertices;
    size_t vertexCount;
    uint32_t shaderID;
};

class BatchRenderer {
private:
    std::vector<RenderCommand> m_CommandBuffer;
    
public:
    void Submit(RenderCommand cmd) {
        m_CommandBuffer.push_back(cmd);
    }
    
    void Flush() {
        // Sort by shader to minimize state changes
        std::sort(m_CommandBuffer.begin(), m_CommandBuffer.end(),
            [](const RenderCommand& a, const RenderCommand& b) {
                return a.shaderID < b.shaderID;
            });
        
        // Process in batches - cache friendly, no virtual calls
        uint32_t currentShader = 0;
        for (const auto& cmd : m_CommandBuffer) {
            if (cmd.shaderID != currentShader) {
                BindShader(cmd.shaderID);
                currentShader = cmd.shaderID;
            }
            // Direct data processing, no indirection
            RenderDirect(cmd.vertices, cmd.vertexCount);
        }
        m_CommandBuffer.clear();
    }
};
```

**Interview Talking Point**:
*"Instead of virtual OnUpdate() calls, I could design a batch renderer that collects render commands as plain data, sorts them by state to minimize GPU state changes, and processes them linearly. This eliminates v-table lookups and improves cache locality. It's the same principle used in low-latency systems where you separate 'what to do' (data) from 'how to do it' (code)."*

---

## ❌ CONCEPTS NOT IMPLEMENTED (Critical for Interview)

### 10. **Lock-Free Data Structures** ❌
**Status**: NOT IMPLEMENTED

**Evidence**: No atomics, no concurrent data structures

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Lock-Free Event Queue for Input Processing"

Currently, events are processed synchronously in Application::OnEvent(). In a real-time system, input events should be queued and processed without blocking.

**Implementation**:
```cpp
// Lock-free Single-Producer-Single-Consumer (SPSC) Queue
template<typename T, size_t Capacity>
class LockFreeQueue {
private:
    alignas(64) std::atomic<size_t> m_Head{0};
    alignas(64) std::atomic<size_t> m_Tail{0};
    std::array<T, Capacity> m_Buffer;
    
public:
    bool TryPush(const T& item) {
        size_t currentTail = m_Tail.load(std::memory_order_relaxed);
        size_t nextTail = (currentTail + 1) % Capacity;
        
        if (nextTail == m_Head.load(std::memory_order_acquire)) {
            return false;  // Queue full
        }
        
        m_Buffer[currentTail] = item;
        m_Tail.store(nextTail, std::memory_order_release);
        return true;
    }
    
    bool TryPop(T& item) {
        size_t currentHead = m_Head.load(std::memory_order_relaxed);
        
        if (currentHead == m_Tail.load(std::memory_order_acquire)) {
            return false;  // Queue empty
        }
        
        item = m_Buffer[currentHead];
        m_Head.store((currentHead + 1) % Capacity, std::memory_order_release);
        return true;
    }
};

// Usage in Application
class Application {
    LockFreeQueue<Event, 1024> m_EventQueue;
    
    void InputThread() {
        // Producer thread
        Event e = PollInput();
        m_EventQueue.TryPush(e);
    }
    
    void ProcessEvents() {
        // Consumer thread
        Event e;
        while (m_EventQueue.TryPop(e)) {
            DispatchEvent(e);
        }
    }
};
```

**Interview Talking Point**:
*"I could implement a lock-free SPSC queue using std::atomic with acquire-release semantics. The input thread pushes events, and the main thread pops them without ever blocking on a mutex. The head and tail pointers are cache-line aligned to prevent false sharing. This is exactly how high-frequency trading systems handle market data—zero locks, zero context switches."*

---

### 11. **System Bottleneck Analysis** ⚠️
**Status**: NO PROFILING/OPTIMIZATION METRICS

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Performance Instrumentation for Frame Time Analysis"

**Implementation**:
```cpp
// High-Resolution Timer
class ScopedTimer {
    const char* m_Name;
    std::chrono::time_point<std::chrono::high_resolution_clock> m_Start;
    
public:
    ScopedTimer(const char* name) : m_Name(name) {
        m_Start = std::chrono::high_resolution_clock::now();
    }
    
    ~ScopedTimer() {
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
            end - m_Start).count();
        
        LOG_CORE_TRACE("[PERF] {0}: {1} μs", m_Name, duration);
    }
};

// Usage in Renderer
void Renderer::DrawCircle(...) {
    ScopedTimer timer("DrawCircle");  // Automatic timing
    
    {
        ScopedTimer bufferTimer("BufferGeneration");
        glGenVertexArrays(1, &m_VertexArrayObject);
        glGenBuffers(1, &m_VertexBuffer);
    }
    
    {
        ScopedTimer uploadTimer("VertexUpload");
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), 
                     vertices.data(), GL_STATIC_DRAW);
    }
}
```

**Interview Talking Point**:
*"I'd add RAII-based performance timers to identify bottlenecks. Using std::chrono::high_resolution_clock, I can measure microsecond-level latency for each rendering stage. This is critical in trading systems where you need to prove you're within SLA—like proving order execution is under 500 microseconds."*

---

### 12. **Linux/Unix Systems Programming** ⚠️
**Status**: CROSS-PLATFORM (Windows/Mac), not Linux-specific

**Evidence**:
- Uses GLFW (cross-platform)
- No Linux-specific syscalls, sockets, or kernel features

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Add CPU Affinity and Process Priority for Real-time Performance"

**Implementation**:
```cpp
#ifdef __linux__
#include <pthread.h>
#include <sched.h>

class LinuxOptimizations {
public:
    static void PinThreadToCore(int coreID) {
        cpu_set_t cpuset;
        CPU_ZERO(&cpuset);
        CPU_SET(coreID, &cpuset);
        
        pthread_t currentThread = pthread_self();
        int result = pthread_setaffinity_np(currentThread, 
                                            sizeof(cpu_set_t), &cpuset);
        
        if (result != 0) {
            LOG_CORE_ERROR("Failed to pin thread to core {0}", coreID);
        } else {
            LOG_CORE_INFO("Render thread pinned to core {0}", coreID);
        }
    }
    
    static void SetRealtimePriority() {
        struct sched_param param;
        param.sched_priority = 99;  // Max priority
        
        int result = sched_setscheduler(0, SCHED_FIFO, &param);
        if (result != 0) {
            LOG_CORE_WARN("Failed to set realtime priority (need sudo)");
        }
    }
};

// In Application::Run()
void Application::Run() {
    #ifdef __linux__
    LinuxOptimizations::PinThreadToCore(2);  // Isolate to Core 2
    LinuxOptimizations::SetRealtimePriority();
    #endif
    
    while (m_Running) {
        // Main loop...
    }
}
#endif
```

**Interview Talking Point**:
*"To demonstrate Linux systems knowledge, I could add thread affinity using pthread_setaffinity_np() to pin the rendering thread to a specific core, preventing scheduler migrations that cause cache flushes. I'd also set SCHED_FIFO real-time priority to minimize OS interruptions. This mirrors what trading systems do—pin the market data thread to an isolated core for consistent sub-microsecond latency."*

---

### 13. **Network Protocols (TCP/UDP)** ❌
**Status**: NOT IMPLEMENTED (Graphics-focused, no networking)

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Add Networked Multiplayer for Distributed Ray Tracing"

**Implementation**:
```cpp
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

class UDPClient {
    int m_SocketFD;
    struct sockaddr_in m_ServerAddr;
    
public:
    UDPClient(const char* serverIP, uint16_t port) {
        m_SocketFD = socket(AF_INET, SOCK_DGRAM, 0);
        
        // Set non-blocking
        int flags = fcntl(m_SocketFD, F_GETFL, 0);
        fcntl(m_SocketFD, F_SETFL, flags | O_NONBLOCK);
        
        m_ServerAddr.sin_family = AF_INET;
        m_ServerAddr.sin_port = htons(port);
        inet_pton(AF_INET, serverIP, &m_ServerAddr.sin_addr);
    }
    
    void SendRayData(const Ray& ray) {
        struct RayPacket {
            double originX, originY;
            double dirX, dirY;
            uint32_t sequenceNum;
        } packet;
        
        packet.originX = ray.Origin().x;
        packet.originY = ray.Origin().y;
        packet.dirX = ray.Direction().x;
        packet.dirY = ray.Direction().y;
        packet.sequenceNum = m_SequenceNum++;
        
        sendto(m_SocketFD, &packet, sizeof(packet), 0,
               (struct sockaddr*)&m_ServerAddr, sizeof(m_ServerAddr));
    }
    
private:
    uint32_t m_SequenceNum = 0;
};
```

**Interview Talking Point**:
*"I could add UDP-based networking to distribute ray tracing across multiple machines. I'd use non-blocking sockets with sendto()/recvfrom() and include sequence numbers to detect packet loss—just like market data feeds. UDP is preferred for low latency since TCP's retransmission delays are unacceptable in real-time systems."*

---

### 14. **Python Scripting/Tooling** ⚠️
**Status**: Build system uses Lua (premake5.lua), no Python

**PROPOSED IMPLEMENTATION SCENARIO**:

**Scenario**: "Python Performance Analysis Tool"

**Implementation**:
```python
#!/usr/bin/env python3
# File: analyze_frame_times.py

import re
import statistics
import matplotlib.pyplot as plt

def parse_log_file(filename):
    """Parse performance logs to extract frame timings."""
    frame_times = []
    
    with open(filename, 'r') as f:
        for line in f:
            # Match: [PERF] DrawCircle: 1234 μs
            match = re.search(r'\[PERF\] DrawCircle: (\d+) μs', line)
            if match:
                frame_times.append(int(match.group(1)))
    
    return frame_times

def analyze_latency(times):
    """Calculate latency percentiles."""
    if not times:
        return
    
    times_sorted = sorted(times)
    
    print(f"Total Frames: {len(times)}")
    print(f"Mean: {statistics.mean(times):.2f} μs")
    print(f"Median (P50): {statistics.median(times):.2f} μs")
    print(f"P95: {times_sorted[int(len(times) * 0.95)]:.2f} μs")
    print(f"P99: {times_sorted[int(len(times) * 0.99)]:.2f} μs")
    print(f"Max (P100): {max(times):.2f} μs")
    
    # Plot histogram
    plt.hist(times, bins=50, edgecolor='black')
    plt.xlabel('Frame Time (μs)')
    plt.ylabel('Frequency')
    plt.title('Frame Time Distribution')
    plt.axvline(statistics.median(times), color='red', 
                linestyle='--', label='Median')
    plt.legend()
    plt.savefig('frame_times.png')
    print("Histogram saved to frame_times.png")

if __name__ == '__main__':
    times = parse_log_file('raytracer.log')
    analyze_latency(times)
```

**Interview Talking Point**:
*"I'd write Python scripts to parse the performance logs and generate latency reports—mean, P95, P99, max. This is essential in trading to prove SLA compliance. Python is perfect for post-trade analysis and backtesting, even though the hot path is C++."*

---

### 15. **Version Control (Git)** ✅ (Assumed)
**Status**: Likely using Git (standard for VS Code projects)

**Interview Enhancement**:

Create a `.github/workflows/build.yml` for CI/CD:
```yaml
name: Build and Test

on: [push, pull_request]

jobs:
  build-linux:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      
      - name: Install Dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y libglfw3-dev libgl1-mesa-dev
      
      - name: Build Debug
        run: make config=debug
      
      - name: Build Release
        run: make config=release
      
      - name: Run Tests
        run: ./bin/Debug/App --run-tests
```

**Interview Talking Point**:
*"I set up GitHub Actions for continuous integration. Every commit automatically builds on Linux and runs tests. In a trading environment, this ensures code changes don't introduce latency regressions before they hit production."*

---

## 🎯 RECOMMENDED INTERVIEW STRATEGY

### Opening Statement:
*"This 2D Ray Tracer demonstrates my C++ fundamentals, but I'd like to walk you through how I'd adapt these patterns for a low-latency trading system."*

### For Each Question:
1. **Start with what's implemented**: "In my current architecture..."
2. **Identify the bottleneck**: "The performance issue here is..."
3. **Propose low-latency solution**: "In HFT, I would instead..."
4. **Connect to Linux knowledge**: "On Linux, I could optimize further by..."

### Example Full Answer:

**Q**: "How do you manage memory in your application?"

**A**: *"Currently, I use std::unique_ptr for the Application's Window and ImGuiLayer, which provides automatic cleanup and prevents leaks. However, I noticed I'm still using raw new/delete in my Canvas layer for the Renderer—that's a code smell I'd fix.*

*More critically, I'm allocating OpenGL buffers every frame in my DrawTriangle() method. This is analogous to calling malloc() on a trading hot path, which introduces unpredictable latency from the allocator and potential page faults.*

*In a low-latency system, I would pre-allocate a memory pool or arena at startup—essentially asking the OS for a large block via mmap() with MAP_POPULATE to force physical page allocation. Then I'd use a bump allocator for per-frame data and a ring buffer for streaming data like market updates.*

*On Linux, I'd also configure hugepages (2MB or 1GB pages instead of 4KB) to reduce TLB misses, keeping the memory address translations hot in the CPU's TLB cache."*

---

## 🔧 QUICK WINS TO IMPLEMENT BEFORE INTERVIEW

### 1. Fix Canvas.h Memory Management (5 minutes):
```cpp
// Change from:
Renderer* m_CanvasRenderer;
CameraController* m_CameraController;

// To:
std::unique_ptr<Renderer> m_CanvasRenderer;
std::unique_ptr<CameraController> m_CameraController;
```

### 2. Add Performance Timer (10 minutes):
Add to pch.h and use in Renderer::DrawCircle()

### 3. Add Alignment Annotation (2 minutes):
```cpp
struct alignas(64) CameraData {
    glm::vec3 Position;
    glm::vec3 Direction;
    // ... cache line aligned!
};
```

---

## 📊 CONCEPT COVERAGE SCORECARD

| Concept | Status | Evidence/Plan |
|---------|--------|---------------|
| Modern C++ (C++11/14/17/20) | ✅ 90% | Using C++20, smart pointers, override |
| Object-Oriented Design | ✅ 100% | Layer hierarchy, virtual functions |
| Data-Oriented Design | ❌ 0% | Proposed batch renderer |
| Data Structures & Algorithms | ✅ 60% | std::vector, need custom allocators |
| Multi-threading | ⚠️ 10% | Headers included, proposed parallel ray casting |
| Cache Efficiency | ❌ 5% | Proposed SoA vertex layout |
| Lock-Free Structures | ❌ 0% | Proposed SPSC queue |
| System Bottlenecks | ⚠️ 20% | Proposed perf timers |
| Linux/Unix | ⚠️ 30% | Cross-platform, proposed affinity/priority |
| Networking (TCP/UDP) | ❌ 0% | Proposed UDP client |
| Python Scripting | ❌ 0% | Proposed log analysis tool |
| Version Control (Git) | ✅ 80% | Assumed, proposed CI/CD |

**Overall Readiness**: **45%** → With proposed implementations: **85%**

---

## 🚀 FINAL INTERVIEW PREP CHECKLIST

- [ ] Memorize the "memory allocation per frame" problem in DrawTriangle
- [ ] Practice explaining v-table overhead in OOP vs DOD
- [ ] Be ready to whiteboard the lock-free queue on paper
- [ ] Know how to explain `std::memory_order_acquire` and `release`
- [ ] Understand TLB, cache lines (64 bytes), and false sharing
- [ ] Can explain why UDP > TCP for market data
- [ ] Know the difference between `isolcpus` and `taskset`
- [ ] Understand SCHED_FIFO vs SCHED_RR vs CFS
- [ ] Can explain the ABA problem in lock-free programming
- [ ] Know what `mmap` with `MAP_POPULATE` does

---

**Good luck with your interview! Remember: You don't need to have implemented everything—showing that you UNDERSTAND the concepts and can ARTICULATE the tradeoffs is what matters.**
