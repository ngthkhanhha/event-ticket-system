#pragma once
#include <string>
#include <optional>
#include <chrono>
#include <memory>
#include <cstdint>

namespace TicketSystem {

// Alias cho thời gian hệ thống
using TimePoint = std::chrono::system_clock::time_point;

// ==========================================
// 1. User Entity
// ==========================================
struct User {
    uint64_t id;
    std::string username;
    std::string email;
    std::string password_hash;
    TimePoint created_at;
};

// ==========================================
// 2. Event Entity
// ==========================================
struct Event {
    uint64_t id;
    std::string name;
    std::optional<std::string> desc;
    TimePoint start_time;
    TimePoint end_time;
    uint32_t total_tickets;
    TimePoint created_at;
};

// ==========================================
// 3. Ticket Entity
// ==========================================
enum class TicketStatus {
    Available,
    Pending,
    Sold
};

struct Ticket {
    uint64_t id;
    std::shared_ptr<Event> event;
    double price;
    TicketStatus status;
    
    // Version dùng cho Optimistic Locking
    uint64_t version;
    
    TimePoint created_at;
    TimePoint updated_at;
};

// ==========================================
// 4. Order Entity
// ==========================================
enum class OrderStatus {
    Pending,
    Completed,
    Cancelled,
    Failed
};

struct Order {
    uint64_t id;
    std::shared_ptr<User> user;
    std::shared_ptr<Ticket> ticket;
    OrderStatus status;
    TimePoint created_at;
    TimePoint updated_at;
};

} // namespace TicketSystem
