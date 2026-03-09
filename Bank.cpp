#include "Bank.h"

EventResult::EventResult(EventType type, int customerId, int bankerOrOfficerId, int timePoint)
    : type(type)
    , customerId(customerId)
    , bankerOrOfficerId(bankerOrOfficerId)
    , timePoint(timePoint)
{}

std::ostream& operator<<(std::ostream& s, const EventResult& r)
{
    switch(r.type)
    {
        case ARRIVAL:
            s << "Customer(" << r.customerId
              << ") arrived at the bank." << std::endl;
            break;
        case QUEUE_ENTERED:
            s << "Customer(" << r.customerId
              << ") entered the queue at position " << r.bankerOrOfficerId << "." << std::endl;
            break;
        case QUEUE_EXITED:
            s << "Customer(" << r.customerId
              << ") exited the queue and was dispatched by Officer("
              << r.bankerOrOfficerId << ")." << std::endl;
            break;
        case SERVICE_STARTED:
            s << "Banker(" << r.bankerOrOfficerId
              << ") started serving Customer(" << r.customerId << ")." << std::endl;
            break;
        case SERVICE_COMPLETED:
            s << "Service for Customer(" << r.customerId
              << ") by Banker(" << r.bankerOrOfficerId
              << ") is completed." << std::endl;
            break;
        case INVALID_EVENT:
            s << "Invalid Event!" << std::endl;
            break;
        case FINISHED:
            s << "Simulation has finished." << std::endl;
            break;
    }

    return s;
}

Bank::Bank(int numBankers,
           const int* bankerServiceTimes,
           int numSecurityOfficers,
           const int* officerDispatchTimes,
           int bankersStartTime)
    : waitingQueue(numSecurityOfficers)
    , numberOfBankers(numBankers)
    , numberOfSecurityOfficers(numSecurityOfficers)
    , currentTime(0)
    , startTime(bankersStartTime)
{
    bankers = new Banker[numberOfBankers];
    for (int i = 0; i < numberOfBankers; ++i) {
        bankers[i] = Banker(i, bankerServiceTimes[i]);
        eventQueue.InsertItem(Event(currentTime + startTime, SERVICE_STARTED, Customer(), i));
    }

    securityOfficers = new SecurityOfficer[numberOfSecurityOfficers];
    for (int i = 0; i < numberOfSecurityOfficers; ++i) {
        securityOfficers[i] = SecurityOfficer(i, officerDispatchTimes[i]);
    }

}

Bank::~Bank()
{
    delete [] bankers;
    delete[] securityOfficers;
}

void Bank::AddCustomer(int id, int priority)
{
  // 1. Yeni bir müşteri nesnesi oluşturulur.
    // Customer(id, priority, serviceTime) yapısına göre serviceTime 0 olarak başlatılır.
    Customer newCustomer(id, priority, 0);

    // 2. Bir ARRIVAL (Varış) olayı oluşturulur.
    // Başlangıç zamanı 0, Banker/Officer ID atanmadığı için -1 verilir.
    Event arrivalEvent(0, ARRIVAL, newCustomer, -1);

    // 3. Olay kuyruğuna (eventQueue) eklenir.
    // eventQueue.InsertItem sayesinde zamana göre otomatik sıralanır.
    eventQueue.InsertItem(arrivalEvent);
}

EventResult Bank::DoSingleEventIteration()
{
    if (eventQueue.IsEmpty())
        return EventResult(FINISHED, -1, -1, currentTime);

    Event ev = eventQueue.RemoveFirstItem();
    currentTime = ev.getTimePoint();

    EventResult result(
        ev.getType(),
        ev.getCustomer().getId(),
        ev.getBankerOrOfficerId(),
        currentTime
    );

    switch (ev.getType())
    {
        case ARRIVAL:
        {
            int queueIndex = waitingQueue.Enqueue(ev.getCustomer());
            Event e(currentTime, QUEUE_ENTERED, ev.getCustomer(), queueIndex);
            eventQueue.InsertItem(e);
            break;
        }

        case QUEUE_ENTERED:
        {
            int officerId = ev.getBankerOrOfficerId();

            if (waitingQueue.GetSizeOfQueue(officerId) == 1)
            {
                int t = currentTime + securityOfficers[officerId].getDispatchTime();
                Event e(t, QUEUE_EXITED, ev.getCustomer(), officerId);
                eventQueue.InsertItem(e);
            }
            break;
        }

        case QUEUE_EXITED:
        {
            int officerId = ev.getBankerOrOfficerId();
            Customer c = waitingQueue.Dequeue(officerId);
            serviceQueue.InsertItem(c);

            if (!waitingQueue.GetQueue(officerId).IsEmpty())
            {
                Customer next = waitingQueue.GetQueue(officerId).Front();
                int t = currentTime + securityOfficers[officerId].getDispatchTime();
                Event e(t, QUEUE_EXITED, next, officerId);
                eventQueue.InsertItem(e);
            }
            break;
        }

        case SERVICE_STARTED:
        {
            int bankerId = ev.getBankerOrOfficerId();

            if (!serviceQueue.IsEmpty())
            {
                Customer c = serviceQueue.RemoveFirstItem();
                int t = currentTime
                        + bankers[bankerId].getServiceTime()
                        + c.getServiceTime();

                Event e(t, SERVICE_COMPLETED, c, bankerId);
                eventQueue.InsertItem(e);
            }
            break;
        }

        case SERVICE_COMPLETED:
        {
            int bankerId = ev.getBankerOrOfficerId();

            if (!serviceQueue.IsEmpty())
            {
                Event e(currentTime, SERVICE_STARTED, Customer(), bankerId);
                eventQueue.InsertItem(e);
            }
            break;
        }

        default:
            break;
    }

    if (eventQueue.IsEmpty())
    {
        Event e(currentTime, FINISHED, Customer(), -1);
        eventQueue.InsertItem(e);
    }

    return result;
}


std::ostream& operator<<(std::ostream& stream, const Bank& b)
{
    stream << "Bank State at Time " << b.currentTime << ":\n";
    stream << "Waiting Queue:\n" << b.waitingQueue << "\n";
    stream << "Service Queue:" << b.serviceQueue << "\n";
    stream << "Event Queue:" << b.eventQueue << "\n";
    return stream;
}