require 'spec_helper'
require 'num4primchk'

RSpec.describe Num4PrimChkLib do
    context 'normal' do
        let!(:n) { 13 }
        it '#trial_sqrt' do
            expect(
                Num4PrimChkLib.trial_sqrt(n)
            ).to be true
        end
        it '#trial_wheel' do
            expect(
                Num4PrimChkLib.trial_wheel(n)
            ).to be true
        end
        it '#trial_fermat' do
            expect(
                Num4PrimChkLib.trial_fermat(n)
            ).to be true
        end
        it '#trial_mr' do
            expect(
                Num4PrimChkLib.trial_mr(n)
            ).to be true
        end
    end
    context 'raise' do
        let!(:n) { 15 }
        it '#trial_sqrt' do
            expect(
                Num4PrimChkLib.trial_sqrt(n)
            ).to be false
        end
        it '#trial_wheel' do
            expect(
                Num4PrimChkLib.trial_wheel(n)
            ).to be false
        end
        it '#trial_fermat' do
            expect(
                Num4PrimChkLib.trial_fermat(n)
            ).to be false
        end
        it '#trial_mr' do
            expect(
                Num4PrimChkLib.trial_mr(n)
            ).to be false
        end
    end
end


