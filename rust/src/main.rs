use std::sync::atomic::Ordering::SeqCst;
use std::time::Instant;
use std::sync::atomic::{AtomicU64, Ordering};

static NUMS_TESTED: AtomicU64 = AtomicU64::new(0);
static NUMS_FOUND: AtomicU64 = AtomicU64::new(0);
static LOOPS: AtomicU64 = AtomicU64::new(0);

fn evaluate_result(num: u64, butt_head_num: u64)
{
//    println!("Testing %lu,%lu\n", num, butt_head_num);
    if butt_head_num == (num * 3)
    {
        println!("Butt head tripler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }

    if butt_head_num == (num * 4)
    {
        println!("Butt head quadroupler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }

    if butt_head_num == (num * 5)
    {
        println!("Butt head quintoupler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }

    if butt_head_num == (num * 6)
    {
        println!("Butt head sextoupler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }

    if butt_head_num == (num * 7)
    {
        println!("Butt head septoupler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }

    if butt_head_num == (num * 8)
    {
        println!("Butt head octoupler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }

    if butt_head_num == (num * 9)
    {
        println!("Butt head nonupler! {} -> {}", num, butt_head_num);
        NUMS_FOUND.fetch_add(1, Ordering::SeqCst);
    }
}

fn optimized()
{
    let multiplier_from: u64 = 10;
    let multiplier_to: u64 = 100000;

    let mut multiplier: u64 = multiplier_from;
    while multiplier <= multiplier_to
    {
        let num_from: u64  = multiplier;
        let num_to: u64 = (multiplier * 10) - 1;

        // Go by tens through the core numbers, testing the moving digits around it.
        // The core is the part of the number that doesn't move.
        let mut butt_head_core: u64 = multiplier / 10;
        while butt_head_core < multiplier
        {
            let core: u64 = butt_head_core * 10;
            for moving_digit in 1..10
            {
                let num: u64 = core + moving_digit;
                let butt_head_num: u64 = butt_head_core + (moving_digit * multiplier);

                if butt_head_num > num
                {
                    evaluate_result(num, butt_head_num);
                }

                LOOPS.fetch_add(1, Ordering::SeqCst);
            }

            butt_head_core += 1;
        }

        NUMS_TESTED.fetch_add(num_to - num_from + 1, Ordering::SeqCst);

        multiplier *= 10;
    }
}

fn simple()
{
    let num_from: u64 = 10;
    let num_to: u64 = 1000000;

    for num in num_from..num_to
    {
        let moving_digit: u64 = num % 10;
        let mut butt_head_num: u64 = num / 10;

        let mut multiplier: u64 = 10;
        while multiplier < 1000000000
        {
            if butt_head_num < multiplier
            {
                butt_head_num = butt_head_num + (moving_digit * multiplier);
                break;
            }
            LOOPS.fetch_add(1, Ordering::SeqCst);

            multiplier *= 10;
        }

        if butt_head_num > num
        {
            evaluate_result(num, butt_head_num);
        }
    }

    NUMS_TESTED.fetch_add(num_to - num_from + 1, Ordering::SeqCst);
}

fn main() {
    {
        let start_time =  Instant::now();

        println!("Simple\n===========");

        NUMS_TESTED.store(0, SeqCst);
        NUMS_FOUND.store(0, SeqCst);
        LOOPS.store(0, SeqCst);

        simple();

        let elapsed_time = start_time.elapsed();

        println!("\nDone!\n");

        let elapsed_ns: u64 = (elapsed_time.as_secs() * 1000000000) + (elapsed_time.subsec_nanos() as u64);
        let elapsed_ns_dbl: f64  = elapsed_ns as f64;
        let elapsed_ms: f64 = elapsed_ns_dbl / 1000000.0;

        let nums_tested: u64 = NUMS_TESTED.load(SeqCst);
        let nums_found: u64 = NUMS_FOUND.load(SeqCst);
        println!("Numbers tested: {}", nums_tested);
        println!("Numbers found: {}", nums_found);
        println!("");
        println!("Elapsed time: {} ns ({:.3} ms)", elapsed_ns, elapsed_ms);
        println!("Speed: {:.2} ns/number", elapsed_ns_dbl / (nums_tested as f64));
        println!("Loops: {}", LOOPS.load(SeqCst));
    }

    {
        let start_time =  Instant::now();

        println!("\nOptimized\n===========");

        NUMS_TESTED.store(0, SeqCst);
        NUMS_FOUND.store(0, SeqCst);
        LOOPS.store(0, SeqCst);

        optimized();

        let elapsed_time = start_time.elapsed();

        println!("\nDone!\n");

        let elapsed_ns: u64 = (elapsed_time.as_secs() * 1000000000) + (elapsed_time.subsec_nanos() as u64);
        let elapsed_ns_dbl: f64  = elapsed_ns as f64;
        let elapsed_ms: f64 = elapsed_ns_dbl / 1000000.0;

        let nums_tested: u64 = NUMS_TESTED.load(SeqCst);
        let nums_found: u64 = NUMS_FOUND.load(SeqCst);
        println!("Numbers tested: {}", nums_tested);
        println!("Numbers found: {}", nums_found);
        println!("");
        println!("Elapsed time: {} ns ({:.3} ms)", elapsed_ns, elapsed_ms);
        println!("Speed: {:.2} ns/number", elapsed_ns_dbl / (nums_tested as f64));
        println!("Loops: {}", LOOPS.load(SeqCst));
    }
}
