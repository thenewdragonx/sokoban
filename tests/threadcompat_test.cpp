#include "../src/threadcompat.h"
#include <cassert>
#include <future>
#include <vector>
int main() {
    soko::stop_token token;
    assert(!token.stop_requested());
    { soko::stop_source source; token=source.get_token(); assert(source.request_stop()); assert(!source.request_stop()); }
    assert(token.stop_requested());
    std::atomic<int> finished{0};
    auto task=[&](soko::stop_token t){ while(!t.stop_requested()) std::this_thread::yield(); ++finished; };
    { soko::jthread a(task); soko::jthread b(task); a=std::move(b); assert(!b.joinable()); assert(finished==1); }
    assert(finished==2);
    { std::vector<soko::jthread> workers; for(int i=0;i<32;++i) workers.emplace_back(task); }
    assert(finished==34);
    std::promise<int> p; auto f=p.get_future();
    soko::jthread plain([p=std::move(p)](int x) mutable {p.set_value(x);},42);
    plain.join(); assert(f.get()==42);
    soko::jthread empty; assert(!empty.request_stop());
}
