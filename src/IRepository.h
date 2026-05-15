#pragma once
#include "Models.h"
#include <memory>
#include <optional>
#include <cstdint>

namespace TicketSystem {

class ITicketRepository {
public:
    virtual ~ITicketRepository() = default;
    
    // Lấy thông tin vé theo ticketId
    virtual std::optional<std::shared_ptr<Ticket>> getTicketById(uint64_t ticketId) = 0;
    
    // Cập nhật trạng thái vé với Optimistic Locking
    // Trả về true nếu thành công, false nếu thất bại (do version không khớp)
    virtual bool updateTicketStatus(uint64_t ticketId, TicketStatus newStatus, uint64_t oldVersion) = 0;
};

class IOrderRepository {
public:
    virtual ~IOrderRepository() = default;
    
    // Tạo đơn hàng mới
    virtual std::shared_ptr<Order> createOrder(uint64_t userId, uint64_t ticketId, OrderStatus status) = 0;
};

} // namespace TicketSystem
