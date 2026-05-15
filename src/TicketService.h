#pragma once
#include "Models.h"
#include "IRepository.h"
#include <memory>
#include <optional>

namespace TicketSystem {

class TicketService {
private:
    std::shared_ptr<ITicketRepository> ticketRepo;
    std::shared_ptr<IOrderRepository> orderRepo;
    
    // Retry policy: Thử lại tối đa 3 lần nếu gặp Race Condition
    static constexpr int MAX_RETRIES = 3;

public:
    TicketService(std::shared_ptr<ITicketRepository> tRepo, std::shared_ptr<IOrderRepository> oRepo);

    // Trả về Order nếu thành công, nullopt nếu thất bại/hết vé
    std::optional<std::shared_ptr<Order>> bookTicket(uint64_t userId, uint64_t eventId);
};

} // namespace TicketSystem
