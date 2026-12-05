# ADR-002: Modular Hardware Architecture (Carrier Board + SOM) and FPGA-to-ASIC Economic Transition Model

* **Date:** 2026-12-04
* **Status:** Accepted
* **Author(s):** Xavier Bertaux (@bertauxx72), project founder

## 1. Decision
1. **Physical Decoupling:** A long-lived **Carrier Motherboard** + plug-in **Compute SOM v1 (FPGA)** upgradeable to **Compute SOM v2 (ASIC)** with identical mechanical/electrical pinout.
2. **Strict Build-to-Order:** Zero inventory; production runs only start once firm pre-orders cover 100% of costs.
3. **Pioneer Credit:** SOM v1 (FPGA) buyers receive a registered certificate granting a fixed discount and priority batch allocation on SOM v2 (ASIC), factored directly into the ASIC crowdfunding goal.
