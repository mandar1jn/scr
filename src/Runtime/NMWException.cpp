#include "stdlib.h"

#include <exception>

namespace std {
    static void dthandler() {
        abort();
    }

    static terminate_handler thandler = dthandler;

    void terminate() {
        thandler();
    }

}
