// -Ahmed Amr

#include "Tests.h"
#include "NR_Queue.h"
#include "BusyTech_PQ.h"
#include "Queue.h"

static void test(int& failed, bool correct, const char* name)
{
    cout << (correct ? "PASS: " : "FAIL: ") << name << endl;
    if (!correct) failed++;
}

int runDataStructureTests()
{
    int failed = 0;
    Ticket a(1, NR, 0, 1, 1, 1);
    Ticket b(2, NR, 0, 1, 1, 1);
    Ticket c(3, NR, 0, 1, 1, 1);

    LinkedQueue queue;

    queue.enqueue(&a);
    queue.enqueue(&b);

    test(failed, queue.dequeue() == &a && queue.dequeue() == &b && queue.isEmpty(),
         "LinkedQueue FIFO");

    NR_Queue normal;

    normal.enqueue(&a);
    normal.enqueue(&b);
    normal.enqueue(&c);

    test(failed, normal.cancelByID(2) == &b && normal.dequeue() == &a &&
         normal.dequeue() == &c, "NR_Queue cancellation");


    Ticket u1(11, UR, 4, 1, 1, 1);
    Ticket u2(12, UR, 9, 3, 1, 1);
    Ticket u3(13, UR, 9, 2, 1, 1);

    Ticket u4(10, UR, 9, 2, 1, 1);
    PriQueue<Ticket*> urgent;

    urgent.enqueue(&u1);
    urgent.enqueue(&u2);
    urgent.enqueue(&u3);
    urgent.enqueue(&u4);

    test(failed, urgent.dequeue() == &u4 && urgent.dequeue() == &u3 &&
         urgent.dequeue() == &u2 &&
         urgent.dequeue() == &u1, "UR sorted by PR, QT, RID");


    Technician gt1(4, GT), gt2(2, GT), st(1, ST);

    PriQueue<Technician*> freeGT;

    freeGT.enqueue(&gt1);
    freeGT.enqueue(&gt2);

    test(failed, freeGT.dequeue() == &gt2 && freeGT.dequeue() == &gt1,
         "Free technicians: smallest ID first");


    Ticket work(50, NR, 0, 1, 1, 1);
    Ticket hardware(51, SR, 0, 1, 1, 3);

    work.setAT(2);
    work.setST(2);
    work.setFT(8);
    hardware.setAT(3);
    hardware.setST(3);
    hardware.setFT(8);

    test(failed, gt1.assignTicket(&work) && gt1.isBusy(), "Technician assigns NR");

    test(failed, gt1.releaseTicket(5) == &work && !gt1.isBusy() &&
         work.getStatus() == CANCELLED, "NR cancellation in service");

    test(failed, st.assignTicket(&hardware) && st.releaseTicket(5) == nullptr &&
         st.isBusy() && st.completeTicket(8) == &hardware && !st.isBusy() &&
         hardware.getStatus() == COMPLETED, "SR can complete but not cancel");

    Ticket x(61, NR, 0, 1, 1, 1), y(62, UR, 2, 1, 1, 1);

    Technician t1(7, GT), t2(8, GT);

    t1.assignTicket(&x);
    t2.assignTicket(&y);

    x.setFT(9);
    y.setFT(7);

    BusyTech_PQ busy;

    busy.enqueue(&t1);
    busy.enqueue(&t2);

    test(failed, busy.peek() == &t2 && busy.removeByTicketID(62) == &t2 &&
         busy.dequeue() == &t1, "BusyTechnicians FT and removeByTicketID");

    Queue<Ticket*> generic;

    generic.enqueue(&a);
    generic.enqueue(&b);

    test(failed, generic.peek() == &a && generic.dequeue() == &a &&
         generic.dequeue() == &b, "Generic Queue FIFO");

    normal.enqueue(&a);
    normal.enqueue(&b);
    normal.enqueue(&c);

    test(failed, normal.cancelByID(1) == &a &&
         normal.cancelByID(3) == &c && normal.getCount() == 1 &&
         normal.cancelByID(99) == nullptr, "NR cancellation at front and rear");
    normal.enqueue(&c);

    test(failed, normal.dequeue() == &b && normal.cancelByID(3) == &c &&
         normal.isEmpty(), "NR queue works after removing the rear");

    Ticket firstDone(74, NR, 0, 1, 1, 1);
    Ticket secondDone(75, UR, 1, 1, 1, 1);
    Technician firstTech(9, GT), secondTech(5, GT);

    firstTech.assignTicket(&firstDone);
    secondTech.assignTicket(&secondDone);

    firstDone.setFT(4);
    secondDone.setFT(4);

    busy.enqueue(&secondTech);
    busy.enqueue(&firstTech);

    test(failed, busy.peek() == &firstTech &&
         busy.findByTechnicianID(5) == &secondTech && busy.getCount() == 2,
         "Busy ties use RID; lookup preserves queue order");

    test(failed, busy.removeByTicketID(75, true) == nullptr &&
         busy.removeByTicketID(74, true) == &firstTech &&
         busy.dequeue() == &secondTech && busy.isEmpty(),
         "In-service cancellation removes only NR");

    return failed;
}
