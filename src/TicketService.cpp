#include "TicketService.h"
#include <iostream>
#include <stdexcept>

namespace TicketSystem {

TicketService::TicketService(std::shared_ptr<ITicketRepository> tRepo, std::shared_ptr<IOrderRepository> oRepo)
    : ticketRepo(std::move(tRepo)), orderRepo(std::move(oRepo)) {}

std::optional<std::shared_ptr<Order>> TicketService::bookTicket(uint64_t userId, uint64_t eventId) {
    int attempts = 0;
    
    while (attempts < MAX_RETRIES) {
        attempts++;
        
        // Bước 1: Lấy lên 1 vé đang trống
        auto ticketOpt = ticketRepo->findAvailableTicket(eventId);
        if (!ticketOpt.has_value()) {
            std::cout << "Sự kiện " << eventId << " đã cháy vé (Sold Out).\n";
            return std::nullopt;
        }
        
        auto ticket = ticketOpt.value();
        
        // Bước 2: Thử khóa vé lại (Đổi trạng thái thành Pending bằng Optimistic Locking)
        bool isLocked = ticketRepo->updateTicketStatusWithOptimisticLock(
            ticket->id, 
            TicketStatus::Pending, 
            ticket->version // Phiên bản lúc lấy data lên
        );
        
        if (isLocked) {
            std::cout << "Đã khóa vé (ID: " << ticket->id << ") thành công! Tiến hành tạo Order.\n";
            
            try {
                // Bước 3: Tạo đơn hàng với trạng thái Pending
                auto order = orderRepo->createOrder(userId, ticket->id, OrderStatus::Pending);
                return order;
                
            } catch (const std::exception& e) {
                // Xử lý bù trừ (Saga) nếu lỗi hệ thống tạo Order
                std::cerr << "Lỗi khi tạo Order: " << e.what() << ". Cần nhả khóa vé...\n";
                // Thực thi code nhả vé ở đây (update lại status thành Available)
                return std::nullopt;
            }
        } else {
            // Bước 4: Conflict do đã có luồng khác lấy vé này
            std::cout << "[Conflict] Luồng khác đã mua vé " << ticket->id 
                      << ". Thử lại lần " << attempts << "...\n";
        }
    }
    
    std::cout << "Thất bại sau " << MAX_RETRIES << " lần thử. Hệ thống đang quá tải.\n";
    return std::nullopt;
}

} // namespace TicketSystem
